/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Unit tests for 0.2.3 completion (src/complete/complete.c):
 * commands, files/dirs, variables ($VAR/${VAR}), ~users, and lazy .comp files. */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "check.h"
#include "tam-clam/complete.h"
#include "tam-clam/shell.h"

static bool has_item(const struct tc_comp_list *cl, const char *text)
{
	for (size_t i = 0; i < cl->count; i++) {
		if (strcmp(cl->items[i].text, text) == 0)
			return true;
	}
	return false;
}

static void test_commands_vars_users(void)
{
	struct tc_shell sh;
	tc_shell_init(&sh, "test");
	CHECK(tc_var_set(&sh.vars, "TAM_COMP_ALPHA", "1", 0) == TC_VAR_OK);
	CHECK(tc_var_set(&sh.vars, "TAM_COMP_BETA", "2", 0) == TC_VAR_OK);
	CHECK(tc_alias_set(&sh.aliases, "mycompalias", "echo hi") == 0);

	struct tc_comp_list cl;

	/* Command completion finds builtins and aliases. */
	CHECK(tc_complete(&sh, "pri", 3, 3, &cl) == 0);
	CHECK(has_item(&cl, "printf"));
	tc_comp_list_finish(&cl);

	CHECK(tc_complete(&sh, "mycomp", 6, 6, &cl) == 0);
	CHECK(cl.count == 1 && strcmp(cl.items[0].text, "mycompalias") == 0);
	tc_comp_list_finish(&cl);

	/* Variable completion: $VAR and ${VAR. */
	CHECK(tc_complete(&sh, "echo $TAM_COMP_", 15, 15, &cl) == 0);
	CHECK(cl.count == 2);
	CHECK(has_item(&cl, "TAM_COMP_ALPHA"));
	CHECK(has_item(&cl, "TAM_COMP_BETA"));
	CHECK(tc_comp_common_prefix(&cl) == 9); /* "TAM_COMP_" */
	tc_comp_list_finish(&cl);

	CHECK(tc_complete(&sh, "echo ${TAM_COMP_A", 17, 17, &cl) == 0);
	CHECK(cl.count == 1 && strcmp(cl.items[0].text, "TAM_COMP_ALPHA}") == 0);
	tc_comp_list_finish(&cl);

	/* User-name completion (~ro -> ~root/). */
	CHECK(tc_complete(&sh, "ls ~ro", 6, 6, &cl) == 0);
	CHECK(has_item(&cl, "~root/"));
	tc_comp_list_finish(&cl);

	tc_shell_finish(&sh);
}

/* Common prefix of a hand-built list of texts. */
static size_t lcp_of(const char *const *texts, size_t n, bool truncated)
{
	struct tc_comp_list cl;
	tc_comp_list_init(&cl);
	struct tc_comp_item items[4];
	for (size_t i = 0; i < n; i++) {
		items[i].text = (char *)texts[i];
		items[i].desc = NULL;
		items[i].append_sp = true;
	}
	cl.items = items;
	cl.count = n;
	cl.truncated = truncated;
	return tc_comp_common_prefix(&cl);
}

static void test_common_prefix_boundaries(void)
{
	/* Plain prefix. */
	const char *plain[] = {"alpha.txt", "alps.txt"};
	CHECK(lcp_of(plain, 2, false) == 3);

	/* "foo bar" and "foo(x)" escape as "foo\ bar" and "foo\(x\)": the
	 * shared bytes end in a lone backslash, which must not be inserted. */
	const char *esc[] = {"foo\\ bar", "foo\\(x\\)"};
	CHECK(lcp_of(esc, 2, false) == 3);

	/* An escaped backslash pair is a whole character and may stay. */
	const char *pair[] = {"a\\\\b", "a\\\\c"};
	CHECK(lcp_of(pair, 2, false) == 3);

	/* "caf\xc3\xa9" and "caf\xc3\xa8" share the lead byte of a UTF-8
	 * character; the prefix stops before it. */
	const char *utf[] = {"caf\xc3\xa9", "caf\xc3\xa8"};
	CHECK(lcp_of(utf, 2, false) == 3);

	/* A truncated list may have dropped matches that share less. */
	CHECK(lcp_of(plain, 2, true) == 0);
}

/* The only item, for checks on a list that must hold exactly one. */
static const struct tc_comp_item *only(const struct tc_comp_list *cl)
{
	return cl->count == 1 ? &cl->items[0] : NULL;
}

/* Complete line with the cursor at offset at (or the end when at < 0). */
static int comp_at(struct tc_shell *sh, const char *line, int at,
		   struct tc_comp_list *cl)
{
	size_t len = strlen(line);
	return tc_complete(sh, line, len, at < 0 ? len : (size_t)at, cl);
}

static void test_quotes_vars_midword(void)
{
	char dir[128];
	snprintf(dir, sizeof(dir), "/tmp/tam-clam-comp-q-%ld", (long)getpid());
	(void)mkdir(dir, 0700);
	char f1[192], f2[192], f3[192], bin[192], tool[224];
	snprintf(f1, sizeof(f1), "%s/my file.txt", dir);
	snprintf(f2, sizeof(f2), "%s/it's.txt", dir);
	snprintf(f3, sizeof(f3), "%s/alpha.txt", dir);
	snprintf(bin, sizeof(bin), "%s/bin", dir);
	snprintf(tool, sizeof(tool), "%s/zq tool(1)", bin);
	close(open(f1, O_CREAT | O_WRONLY, 0600));
	close(open(f2, O_CREAT | O_WRONLY, 0600));
	close(open(f3, O_CREAT | O_WRONLY, 0600));
	(void)mkdir(bin, 0700);
	close(open(tool, O_CREAT | O_WRONLY, 0700));

	struct tc_shell sh;
	tc_shell_init(&sh, "test");
	CHECK(tc_var_set(&sh.vars, "TCQ", dir, 0) == TC_VAR_OK);
	struct tc_comp_list cl;
	char line[256], want[256];
	const struct tc_comp_item *it;

	/* Inside double quotes: stays quoted, closes on acceptance. */
	snprintf(line, sizeof(line), "ls \"%s/my f", dir);
	CHECK(comp_at(&sh, line, -1, &cl) == 0);
	snprintf(want, sizeof(want), "\"%s/my file.txt", dir);
	CHECK((it = only(&cl)) && strcmp(it->text, want) == 0 &&
	      it->close == '"' && it->append_sp);
	tc_comp_list_finish(&cl);

	/* Inside single quotes, with a ' in the name. */
	snprintf(line, sizeof(line), "ls '%s/it", dir);
	CHECK(comp_at(&sh, line, -1, &cl) == 0);
	snprintf(want, sizeof(want), "'%s/it'\\''s.txt", dir);
	CHECK((it = only(&cl)) && strcmp(it->text, want) == 0 && it->close == '\'');
	tc_comp_list_finish(&cl);

	/* $VAR and ${VAR} in the directory are kept as typed. */
	CHECK(comp_at(&sh, "ls $TCQ/al", -1, &cl) == 0);
	CHECK((it = only(&cl)) && strcmp(it->text, "$TCQ/alpha.txt") == 0 &&
	      it->close == 0);
	tc_comp_list_finish(&cl);
	CHECK(comp_at(&sh, "ls ${TCQ}/my", -1, &cl) == 0);
	CHECK((it = only(&cl)) && strcmp(it->text, "${TCQ}/my\\ file.txt") == 0);
	tc_comp_list_finish(&cl);
	CHECK(comp_at(&sh, "ls \"$TCQ\"/my", -1, &cl) == 0);
	CHECK((it = only(&cl)) && strcmp(it->text, "\"$TCQ\"/my\\ file.txt") == 0);
	tc_comp_list_finish(&cl);
	CHECK(comp_at(&sh, "ls \"$TCQ/my", -1, &cl) == 0);
	CHECK((it = only(&cl)) && strcmp(it->text, "\"$TCQ/my file.txt") == 0 &&
	      it->close == '"');
	tc_comp_list_finish(&cl);

	/* Forms completion cannot read safely give nothing, not a guess. */
	CHECK(comp_at(&sh, "ls `echo x`/al", -1, &cl) == 0);
	CHECK(cl.count == 0);
	tc_comp_list_finish(&cl);

	/* A ')' or '>' right after a word used to stop the token scan from
	 * advancing, so Tab hung the shell. These must return. */
	CHECK(comp_at(&sh, "ls $(echo x)/al", -1, &cl) == 0);
	tc_comp_list_finish(&cl);
	snprintf(line, sizeof(line), "echo x>%s/al", dir);
	CHECK(comp_at(&sh, line, -1, &cl) == 0);
	snprintf(want, sizeof(want), "%s/alpha.txt", dir);
	CHECK((it = only(&cl)) && strcmp(it->text, want) == 0);
	tc_comp_list_finish(&cl);

	/* --opt=path and VAR=path complete the part after '='. */
	snprintf(line, sizeof(line), "cmd --out=%s/al", dir);
	CHECK(comp_at(&sh, line, -1, &cl) == 0);
	snprintf(want, sizeof(want), "--out=%s/alpha.txt", dir);
	CHECK((it = only(&cl)) && strcmp(it->text, want) == 0);
	tc_comp_list_finish(&cl);

	/* Cursor mid-word: the text after it narrows the matches and is not
	 * repeated; "al|.txt" fits alpha.txt only. */
	snprintf(line, sizeof(line), "ls %s/al.txt", dir);
	CHECK(comp_at(&sh, line, (int)strlen(line) - 4, &cl) == 0);
	snprintf(want, sizeof(want), "%s/alpha", dir);
	CHECK((it = only(&cl)) && strcmp(it->text, want) == 0);
	CHECK(cl.suffix_len == 4);
	tc_comp_list_finish(&cl);

	/* ...and inside quotes, the typed closing quote counts. */
	snprintf(line, sizeof(line), "ls \"%s/my fe.txt\"", dir);
	CHECK(comp_at(&sh, line, (int)strlen(line) - 6, &cl) == 0);
	snprintf(want, sizeof(want), "\"%s/my fil", dir);
	CHECK((it = only(&cl)) && strcmp(it->text, want) == 0 && it->close == 0);
	CHECK(cl.suffix_len == 6);
	tc_comp_list_finish(&cl);

	/* A suffix no match ends with: complete at the cursor only. */
	snprintf(line, sizeof(line), "ls %s/alzz", dir);
	CHECK(comp_at(&sh, line, (int)strlen(line) - 2, &cl) == 0);
	snprintf(want, sizeof(want), "%s/alpha.txt", dir);
	CHECK((it = only(&cl)) && strcmp(it->text, want) == 0 &&
	      !it->append_sp && cl.suffix_len == 0);
	tc_comp_list_finish(&cl);

	/* Command names are escaped like file names. */
	CHECK(tc_var_set(&sh.vars, "PATH", bin, 0) == TC_VAR_OK);
	CHECK(comp_at(&sh, "zq", -1, &cl) == 0);
	CHECK((it = only(&cl)) && strcmp(it->text, "zq\\ tool\\(1\\)") == 0);
	tc_comp_list_finish(&cl);
	CHECK(comp_at(&sh, "zq\\ t", -1, &cl) == 0);
	CHECK(cl.count == 1);
	tc_comp_list_finish(&cl);

	tc_shell_finish(&sh);
	unlink(f1);
	unlink(f2);
	unlink(f3);
	unlink(tool);
	rmdir(bin);
	rmdir(dir);
}

static void test_truncated_list(void)
{
	char dir[128];
	snprintf(dir, sizeof(dir), "/tmp/tam-clam-comp-many-%ld", (long)getpid());
	(void)mkdir(dir, 0700);
	char f[192];
	for (int i = 0; i < TC_COMP_MAX + 1; i++) {
		snprintf(f, sizeof(f), "%s/n%04d", dir, i);
		close(open(f, O_CREAT | O_WRONLY, 0600));
	}

	struct tc_shell sh;
	tc_shell_init(&sh, "test");
	struct tc_comp_list cl;
	char line[192];
	snprintf(line, sizeof(line), "ls %s/n", dir);
	CHECK(tc_complete(&sh, line, strlen(line), strlen(line), &cl) == 0);
	CHECK(cl.truncated);
	CHECK(cl.count == TC_COMP_MAX);
	CHECK(tc_comp_common_prefix(&cl) == 0);
	tc_comp_list_finish(&cl);

	/* Exactly TC_COMP_MAX matches is a complete list. */
	snprintf(f, sizeof(f), "%s/n%04d", dir, TC_COMP_MAX);
	unlink(f);
	CHECK(tc_complete(&sh, line, strlen(line), strlen(line), &cl) == 0);
	CHECK(!cl.truncated);
	CHECK(cl.count == TC_COMP_MAX);
	tc_comp_list_finish(&cl);

	tc_shell_finish(&sh);
	for (int i = 0; i < TC_COMP_MAX; i++) {
		snprintf(f, sizeof(f), "%s/n%04d", dir, i);
		unlink(f);
	}
	rmdir(dir);
}

static void test_files_and_declarative_comp(void)
{
	char dir[128];
	snprintf(dir, sizeof(dir), "/tmp/tam-clam-comp-%ld", (long)getpid());
	(void)mkdir(dir, 0700);

	char sub[160], f1[160], f2[160], fdot[160], fsp[160], cfile[160], fpar[160];
	snprintf(sub, sizeof(sub), "%s/adir", dir);
	snprintf(f1, sizeof(f1), "%s/alpha.txt", dir);
	snprintf(f2, sizeof(f2), "%s/alps.txt", dir);
	snprintf(fdot, sizeof(fdot), "%s/.hidden", dir);
	snprintf(fsp, sizeof(fsp), "%s/my file.txt", dir);
	snprintf(fpar, sizeof(fpar), "%s/doc (1)&$x.md", dir);
	snprintf(cfile, sizeof(cfile), "%s/mytool.comp", dir);
	(void)mkdir(sub, 0700);
	close(open(f1, O_CREAT | O_WRONLY, 0600));
	close(open(f2, O_CREAT | O_WRONLY, 0600));
	close(open(fdot, O_CREAT | O_WRONLY, 0600));
	close(open(fsp, O_CREAT | O_WRONLY, 0600));
	close(open(fpar, O_CREAT | O_WRONLY, 0600));

	FILE *cf = fopen(cfile, "w");
	CHECK(cf != NULL);
	if (cf) {
		fputs("# sample completion\n"
		      "opt --verbose  Verbose output\n"
		      "opt --version  Show version\n"
		      "sub build      Build project\n"
		      "sub bench      Run benchmarks\n", cf);
		fclose(cf);
	}

	struct tc_shell sh;
	tc_shell_init(&sh, "test");
	CHECK(tc_var_set(&sh.vars, "TAM_CLAM_COMPLETIONS_DIR", dir, 0) == TC_VAR_OK);

	struct tc_comp_list cl;
	char line[256];

	/* File completion: hides dotfiles, appends '/' to dirs, escapes spaces. */
	snprintf(line, sizeof(line), "ls %s/a", dir);
	CHECK(tc_complete(&sh, line, strlen(line), strlen(line), &cl) == 0);
	CHECK(cl.count == 3);
	char expect_dir[180];
	snprintf(expect_dir, sizeof(expect_dir), "%s/adir/", dir);
	CHECK(has_item(&cl, expect_dir));
	tc_comp_list_finish(&cl);

	snprintf(line, sizeof(line), "ls %s/my", dir);
	CHECK(tc_complete(&sh, line, strlen(line), strlen(line), &cl) == 0);
	char expect_sp[180];
	snprintf(expect_sp, sizeof(expect_sp), "%s/my\\ file.txt", dir);
	CHECK(has_item(&cl, expect_sp));
	tc_comp_list_finish(&cl);

	/* Shell metacharacters such as '(' are escaped, not only spaces. */
	snprintf(line, sizeof(line), "ls %s/doc", dir);
	CHECK(tc_complete(&sh, line, strlen(line), strlen(line), &cl) == 0);
	char expect_par[200];
	snprintf(expect_par, sizeof(expect_par),
		 "%s/doc\\ \\(1\\)\\&\\$x.md", dir);
	CHECK(cl.count == 1);
	CHECK(has_item(&cl, expect_par));
	tc_comp_list_finish(&cl);

	/* An already-escaped prefix still finds the file. */
	snprintf(line, sizeof(line), "ls %s/doc\\ \\(1", dir);
	CHECK(tc_complete(&sh, line, strlen(line), strlen(line), &cl) == 0);
	CHECK(cl.count == 1);
	CHECK(has_item(&cl, expect_par));
	tc_comp_list_finish(&cl);

	/* Dotfile appears only when '.' prefix is typed. */
	snprintf(line, sizeof(line), "ls %s/.", dir);
	CHECK(tc_complete(&sh, line, strlen(line), strlen(line), &cl) == 0);
	CHECK(cl.count == 1);
	tc_comp_list_finish(&cl);

	/* Declarative .comp: options and subcommands. */
	CHECK(tc_complete(&sh, "mytool --v", 10, 10, &cl) == 0);
	CHECK(cl.count == 2);
	CHECK(has_item(&cl, "--verbose"));
	CHECK(has_item(&cl, "--version"));
	CHECK(cl.items[0].desc != NULL);
	tc_comp_list_finish(&cl);

	CHECK(tc_complete(&sh, "mytool b", 8, 8, &cl) == 0);
	CHECK(has_item(&cl, "build"));
	CHECK(has_item(&cl, "bench"));
	tc_comp_list_finish(&cl);

	tc_shell_finish(&sh);
	unlink(f1);
	unlink(f2);
	unlink(fdot);
	unlink(fsp);
	unlink(fpar);
	unlink(cfile);
	rmdir(sub);
	rmdir(dir);
}

int main(void)
{
	test_commands_vars_users();
	test_files_and_declarative_comp();
	test_common_prefix_boundaries();
	test_truncated_list();
	test_quotes_vars_midword();
	CHECK_DONE("test_complete");
}
