/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Context-aware completion engine: commands, files, variables, user names,
 * and lazy declarative *.comp files for command options & subcommands. */
#define _XOPEN_SOURCE 700
#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "tam-clam/alias.h"
#include "tam-clam/builtins.h"
#include "tam-clam/complete.h"
#include "tam-clam/func.h"
#include "tam-clam/shell.h"
#include "tam-clam/var.h"
#include "tam.h"

void tc_comp_list_init(struct tc_comp_list *cl)
{
	memset(cl, 0, sizeof(*cl));
}

void tc_comp_list_finish(struct tc_comp_list *cl)
{
	if (!cl)
		return;
	for (size_t i = 0; i < cl->count; i++) {
		free(cl->items[i].text);
		free(cl->items[i].desc);
	}
	free(cl->items);
	memset(cl, 0, sizeof(*cl));
}

static int comp_add_q(struct tc_comp_list *cl, const char *text,
		      const char *desc, bool append_sp, char close)
{
	if (cl->count >= TC_COMP_MAX) {
		cl->truncated = true;
		return 0;
	}
	if (cl->count == cl->cap) {
		size_t ncap = cl->cap ? cl->cap * 2 : 32;
		if (ncap > TC_COMP_MAX)
			ncap = TC_COMP_MAX;
		struct tc_comp_item *ni = realloc(cl->items, ncap * sizeof(*ni));
		if (!ni)
			return -1;
		cl->items = ni;
		cl->cap = ncap;
	}
	size_t tlen = strlen(text);
	char *tc = malloc(tlen + 1);
	if (!tc)
		return -1;
	memcpy(tc, text, tlen + 1);

	char *dc = NULL;
	if (desc && *desc) {
		size_t dlen = strlen(desc);
		dc = malloc(dlen + 1);
		if (!dc) {
			free(tc);
			return -1;
		}
		memcpy(dc, desc, dlen + 1);
	}
	cl->items[cl->count].text = tc;
	cl->items[cl->count].desc = dc;
	cl->items[cl->count].append_sp = append_sp;
	cl->items[cl->count].close = close;
	cl->count++;
	return 0;
}

static int comp_add(struct tc_comp_list *cl, const char *text,
		    const char *desc, bool append_sp)
{
	return comp_add_q(cl, text, desc, append_sp, 0);
}

static int cmp_item(const void *a, const void *b)
{
	const struct tc_comp_item *ia = a;
	const struct tc_comp_item *ib = b;
	return strcmp(ia->text, ib->text);
}

static void comp_sort_dedup(struct tc_comp_list *cl)
{
	if (cl->count <= 1)
		return;
	qsort(cl->items, cl->count, sizeof(cl->items[0]), cmp_item);
	size_t w = 1;
	for (size_t i = 1; i < cl->count; i++) {
		if (strcmp(cl->items[i].text, cl->items[w - 1].text) == 0) {
			if (!cl->items[w - 1].desc && cl->items[i].desc) {
				cl->items[w - 1].desc = cl->items[i].desc;
				cl->items[i].desc = NULL;
			}
			free(cl->items[i].text);
			free(cl->items[i].desc);
		} else {
			if (w != i)
				cl->items[w] = cl->items[i];
			w++;
		}
	}
	cl->count = w;
}

size_t tc_comp_common_prefix(const struct tc_comp_list *cl)
{
	if (!cl || cl->count == 0 || cl->truncated)
		return 0;
	const char *first = cl->items[0].text;
	size_t pfx = strlen(first);
	for (size_t i = 1; i < cl->count && pfx > 0; i++) {
		const char *s = cl->items[i].text;
		size_t j = 0;
		while (j < pfx && first[j] == s[j])
			j++;
		pfx = j;
	}
	/* Do not split a UTF-8 character: back up over continuation bytes. */
	while (pfx > 0 && ((unsigned char)first[pfx] & 0xC0) == 0x80)
		pfx--;
	/* Do not end on a backslash that escapes the next, differing byte. */
	size_t bs = 0;
	while (bs < pfx && first[pfx - 1 - bs] == '\\')
		bs++;
	if (bs % 2 == 1)
		pfx--;
	return pfx;
}

static bool is_sep(char c)
{
	return c == ' ' || c == '\t' || c == '\n' || c == ';' ||
	       c == '|' || c == '&' || c == '(' || c == ')' ||
	       c == '<' || c == '>';
}

/* Complete $VAR or ${VAR. Returns true if token was a variable reference. */
static bool try_complete_var(struct tc_shell *sh, const char *tok, size_t tlen,
			     size_t tok_start, struct tc_comp_list *cl)
{
	/* Find the last unescaped '$' inside tok. */
	ssize_t dollar = -1;
	for (size_t i = 0; i < tlen; i++) {
		if (tok[i] == '\\' && i + 1 < tlen) {
			i++;
			continue;
		}
		if (tok[i] == '$')
			dollar = (ssize_t)i;
	}
	if (dollar < 0)
		return false;

	size_t p = (size_t)dollar + 1;
	bool braced = false;
	if (p < tlen && tok[p] == '{') {
		braced = true;
		p++;
	}
	/* Every char after $ / ${ must be valid variable name char. */
	for (size_t i = p; i < tlen; i++) {
		unsigned char c = (unsigned char)tok[i];
		if (!(isalnum(c) || c == '_'))
			return false;
	}

	const char *pfx = tok + p;
	size_t plen = tlen - p;
	const struct tc_var_entry **list = NULL;
	size_t n = 0;
	if (tc_var_list(&sh->vars, 0, &list, &n) != 0)
		return true;

	cl->tok_start = tok_start + p;
	for (size_t i = 0; i < n; i++) {
		if (plen == 0 || strncmp(list[i]->name, pfx, plen) == 0) {
			if (braced) {
				size_t nl = strlen(list[i]->name);
				char *tmp = malloc(nl + 2);
				if (tmp) {
					memcpy(tmp, list[i]->name, nl);
					tmp[nl] = '}';
					tmp[nl + 1] = '\0';
					(void)comp_add(cl, tmp, NULL, false);
					free(tmp);
				}
			} else {
				(void)comp_add(cl, list[i]->name, NULL, true);
			}
		}
	}
	free(list);
	return true;
}

/* Complete ~user when token begins with '~' and has no '/'. */
static bool try_complete_user(const char *tok, size_t tlen,
			      struct tc_comp_list *cl)
{
	if (tlen == 0 || tok[0] != '~' || memchr(tok, '/', tlen) != NULL)
		return false;
	const char *pfx = tok + 1;
	size_t plen = tlen - 1;
	setpwent();
	for (;;) {
		struct passwd *pw = getpwent();
		if (!pw)
			break;
		if (plen == 0 || strncmp(pw->pw_name, pfx, plen) == 0) {
			size_t nl = strlen(pw->pw_name);
			char *tmp = malloc(nl + 3);
			if (tmp) {
				tmp[0] = '~';
				memcpy(tmp + 1, pw->pw_name, nl);
				tmp[nl + 1] = '/';
				tmp[nl + 2] = '\0';
				(void)comp_add(cl, tmp, NULL, false);
				free(tmp);
			}
			if (cl->truncated)
				break;
		}
	}
	endpwent();
	return true;
}

/* A small growable string for building words. */
struct sbuf {
	char *p;
	size_t len, cap;
	bool oom;
};

static void sb_putn(struct sbuf *b, const char *s, size_t n)
{
	if (b->oom)
		return;
	if (b->len + n + 1 > b->cap) {
		size_t nc = b->cap ? b->cap : 64;
		while (nc < b->len + n + 1)
			nc *= 2;
		char *np = realloc(b->p, nc);
		if (!np) {
			b->oom = true;
			return;
		}
		b->p = np;
		b->cap = nc;
	}
	if (n > 0)
		memcpy(b->p + b->len, s, n);
	b->len += n;
	b->p[b->len] = '\0';
}

static void sb_putc(struct sbuf *b, char c)
{
	sb_putn(b, &c, 1);
}

static bool is_name_start(char c)
{
	return isalpha((unsigned char)c) || c == '_';
}

static bool is_name_char(char c)
{
	return isalnum((unsigned char)c) || c == '_';
}

/* The word being completed, read the way the shell will read it. */
struct word {
	struct sbuf lit;  /* text after quote removal and expansion */
	size_t lit_start; /* where the path begins in lit (after VAR= or --opt=) */
	size_t lit_dir;   /* end of the directory part in lit (after the last '/') */
	size_t keep;      /* bytes of the typed word kept verbatim on output */
	char keep_q;      /* quote open at keep: 0, '\'' or '"' */
	char cur_q;       /* quote open at the cursor */
};

/* Append the value of variable name[0..n) to lit. */
static bool put_var(struct tc_shell *sh, struct sbuf *lit, const char *name,
		    size_t n)
{
	char nm[256];
	if (n == 0 || n >= sizeof(nm))
		return false;
	memcpy(nm, name, n);
	nm[n] = '\0';
	const char *val = tc_var_get(&sh->vars, nm);
	if (val)
		sb_putn(lit, val, strlen(val));
	return true;
}

/* Read tok[0..tlen) as the start of one shell word: backslashes, single and
 * double quotes, $NAME and ${NAME}, a leading ~ or ~user before a '/', and a
 * fresh path after an unquoted '=' (VAR=path, --opt=path). Returns false for
 * what completion cannot read safely, such as $(...), `...`, $1 or a '/'
 * that comes only from a variable's value. */
static bool read_word(struct tc_shell *sh, const char *tok, size_t tlen,
		      struct word *w)
{
	memset(w, 0, sizeof(*w));
	sb_putn(&w->lit, "", 0);
	char q = 0;
	size_t part = 0; /* start of the current part of tok */
	bool slash_seen = false;
	size_t i = 0;
	while (i < tlen) {
		char c = tok[i];
		if (q == 0 && i == part && c == '~') {
			size_t j = i + 1;
			while (j < tlen && tok[j] != '/')
				j++;
			if (j == tlen)
				return false; /* ~user alone completes user names */
			const char *home = NULL;
			if (j == i + 1) {
				home = tc_var_get(&sh->vars, "HOME");
			} else {
				char user[256];
				size_t ul = j - i - 1;
				if (ul >= sizeof(user))
					return false;
				for (size_t k = i + 1; k < j; k++) {
					if (!is_name_char(tok[k]) && tok[k] != '-' &&
					    tok[k] != '.')
						return false;
				}
				memcpy(user, tok + i + 1, ul);
				user[ul] = '\0';
				struct passwd *pw = getpwnam(user);
				if (pw)
					home = pw->pw_dir;
			}
			if (!home || !*home)
				return false;
			sb_putn(&w->lit, home, strlen(home));
			i = j;
			continue;
		}
		if (c == '\\' && q != '\'') {
			if (i + 1 >= tlen) {
				i++;
				continue;
			}
			char n = tok[i + 1];
			if (q == '"' && !strchr("$`\"\\\n", n)) {
				sb_putc(&w->lit, '\\');
				i++;
				continue;
			}
			sb_putc(&w->lit, n);
			i += 2;
			if (n == '/') {
				slash_seen = true;
				w->keep = i;
				w->keep_q = q;
				w->lit_dir = w->lit.len;
			}
			continue;
		}
		if (c == '\'' && q != '"') {
			q = q ? 0 : '\'';
			i++;
			continue;
		}
		if (c == '"' && q != '\'') {
			q = q ? 0 : '"';
			i++;
			continue;
		}
		if (c == '`' && q != '\'')
			return false;
		if (c == '$' && q != '\'') {
			size_t j = i + 1;
			if (j == tlen) {
				sb_putc(&w->lit, '$');
				i++;
				continue;
			}
			if (tok[j] == '{') {
				size_t k = j + 1;
				while (k < tlen && is_name_char(tok[k]))
					k++;
				if (k == j + 1 || k >= tlen || tok[k] != '}' ||
				    !is_name_start(tok[j + 1]))
					return false;
				if (!put_var(sh, &w->lit, tok + j + 1, k - j - 1))
					return false;
				i = k + 1;
				continue;
			}
			if (!is_name_start(tok[j]))
				return false;
			size_t k = j;
			while (k < tlen && is_name_char(tok[k]))
				k++;
			if (!put_var(sh, &w->lit, tok + j, k - j))
				return false;
			i = k;
			continue;
		}
		sb_putc(&w->lit, c);
		i++;
		if (c == '=' && q == 0 && !slash_seen) {
			part = i;
			w->keep = i;
			w->keep_q = 0;
			w->lit_start = w->lit.len;
			w->lit_dir = w->lit.len;
		} else if (c == '/') {
			slash_seen = true;
			w->keep = i;
			w->keep_q = q;
			w->lit_dir = w->lit.len;
		}
	}
	w->cur_q = q;
	if (w->lit.oom)
		return false;
	if (memchr(w->lit.p + w->lit_dir, '/', w->lit.len - w->lit_dir))
		return false;
	return true;
}

/* True when c must be backslash-escaped to stay literal in an unquoted
 * word. A leading '~' is handled by the caller. */
static bool needs_escape(char c)
{
	return strchr(" \t\\'\"`$&|;<>()[]{}*?!#", c) != NULL;
}

/* Build the completed word: the typed text through w->keep verbatim, then
 * name quoted the way the cursor is quoted (backslashes outside quotes), so
 * the result can be used as-is for further shell operations. *close gets
 * the quote to close when the completion is accepted. NULL on OOM or for a
 * name with a newline, which no quoting here can carry. */
static char *emit_word(const char *tok, const struct word *w, const char *name,
		       bool is_dir, char *close)
{
	*close = 0;
	if (strchr(name, '\n'))
		return NULL;
	struct sbuf o = {0};
	sb_putn(&o, tok, w->keep);
	char q = w->cur_q;
	if (w->keep_q != q) {
		if (w->keep_q)
			sb_putc(&o, w->keep_q);
		if (q)
			sb_putc(&o, q);
	}
	for (size_t i = 0; name[i]; i++) {
		char c = name[i];
		if (q == '\'' && c == '\'') {
			sb_putn(&o, "'\\''", 4);
			continue;
		}
		if ((q == '"' && strchr("$`\"\\", c)) ||
		    (q == 0 && (needs_escape(c) || (i == 0 && c == '~'))))
			sb_putc(&o, '\\');
		sb_putc(&o, c);
	}
	if (is_dir)
		sb_putc(&o, '/');
	else
		*close = q;
	if (o.oom) {
		free(o.p);
		return NULL;
	}
	return o.p;
}

static void complete_files(struct tc_shell *sh, const char *tok, size_t tlen,
			   bool dirs_only, bool exec_only, struct tc_comp_list *cl)
{
	struct word w;
	if (!read_word(sh, tok, tlen, &w)) {
		free(w.lit.p);
		return;
	}
	char *dir = (w.lit_dir > w.lit_start)
		? strndup(w.lit.p + w.lit_start, w.lit_dir - w.lit_start)
		: strdup(".");
	const char *base = w.lit.p + w.lit_dir;
	size_t blen = strlen(base);
	DIR *dp = dir ? opendir(dir) : NULL;
	if (!dp) {
		free(dir);
		free(w.lit.p);
		return;
	}

	struct dirent *de;
	while ((de = readdir(dp)) != NULL && !cl->truncated) {
		const char *nm = de->d_name;
		if (strcmp(nm, ".") == 0 || strcmp(nm, "..") == 0)
			continue;
		if (nm[0] == '.' && (blen == 0 || base[0] != '.'))
			continue;
		if (blen > 0 && strncmp(nm, base, blen) != 0)
			continue;

		char *full = tam_path_join(dir, nm);
		if (!full)
			break;
		struct stat st;
		bool is_dir = (stat(full, &st) == 0 && S_ISDIR(st.st_mode));
		bool ok = true;
		if (dirs_only && !is_dir)
			ok = false;
		else if (exec_only && !is_dir && access(full, X_OK) != 0)
			ok = false;
		free(full);
		if (!ok)
			continue;

		char close;
		char *esc = emit_word(tok, &w, nm, is_dir, &close);
		if (!esc)
			continue;
		(void)comp_add_q(cl, esc, NULL, !is_dir, close);
		free(esc);
	}
	closedir(dp);
	free(dir);
	free(w.lit.p);
}

/* Add command name nm, quoted like the typed word w. */
static void add_command(struct tc_comp_list *cl, const char *tok,
			const struct word *w, const char *nm, const char *desc)
{
	char close;
	char *esc = emit_word(tok, w, nm, false, &close);
	if (!esc)
		return;
	(void)comp_add_q(cl, esc, desc, true, close);
	free(esc);
}

static void complete_command_names(struct tc_shell *sh, const char *tok,
				   const struct word *w, struct tc_comp_list *cl);

static void complete_commands(struct tc_shell *sh, const char *tok, size_t tlen,
			      struct tc_comp_list *cl)
{
	if (memchr(tok, '/', tlen) != NULL) {
		complete_files(sh, tok, tlen, false, true, cl);
		return;
	}
	struct word w;
	if (read_word(sh, tok, tlen, &w) && w.keep == 0)
		complete_command_names(sh, tok, &w, cl);
	free(w.lit.p);
}

static void complete_command_names(struct tc_shell *sh, const char *tok,
				   const struct word *w, struct tc_comp_list *cl)
{
	const char *lit = w->lit.p;
	size_t tlen = w->lit.len;

	/* 1. Builtins. */
	for (size_t i = 0; ; i++) {
		const struct tc_builtin *bi = tc_builtin_at(i);
		if (!bi)
			break;
		if (tlen == 0 || strncmp(bi->name, lit, tlen) == 0)
			add_command(cl, tok, w, bi->name, "builtin");
	}

	/* 2. Aliases. */
	const struct tc_alias_entry **alist = NULL;
	size_t an = 0;
	if (tc_alias_list(&sh->aliases, &alist, &an) == 0) {
		for (size_t i = 0; i < an; i++) {
			if (tlen == 0 || strncmp(alist[i]->name, lit, tlen) == 0)
				add_command(cl, tok, w, alist[i]->name, "alias");
		}
		free(alist);
	}

	/* 3. Functions. */
	for (size_t i = 0; i < sh->funcs.cap; i++) {
		if (!sh->funcs.slots[i])
			continue;
		const char *fn = sh->funcs.slots[i]->name;
		if (tlen == 0 || strncmp(fn, lit, tlen) == 0)
			add_command(cl, tok, w, fn, "function");
	}

	/* 4. Executables in $PATH. */
	const char *path = tc_var_get(&sh->vars, "PATH");
	if (!path || !*path)
		return;
	for (const char *p = path; *p && !cl->truncated; ) {
		const char *colon = strchr(p, ':');
		size_t dlen = colon ? (size_t)(colon - p) : strlen(p);
		char *dir = NULL;
		if (dlen == 0) {
			dir = strdup(".");
		} else {
			dir = malloc(dlen + 1);
			if (dir) {
				memcpy(dir, p, dlen);
				dir[dlen] = '\0';
			}
		}
		if (dir) {
			DIR *dp = opendir(dir);
			if (dp) {
				struct dirent *de;
				while ((de = readdir(dp)) != NULL && !cl->truncated) {
					const char *nm = de->d_name;
					if (nm[0] == '.')
						continue;
					if (tlen > 0 && strncmp(nm, lit, tlen) != 0)
						continue;
					char *full = tam_path_join(dir, nm);
					if (!full)
						break;
					struct stat st;
					if (stat(full, &st) == 0 && !S_ISDIR(st.st_mode) &&
					    access(full, X_OK) == 0) {
						add_command(cl, tok, w, nm, NULL);
					}
					free(full);
				}
				closedir(dp);
			}
			free(dir);
		}
		if (!colon)
			break;
		p = colon + 1;
	}
}

/* Lazy declarative completion file loader: looks for <cmd>.comp. */
static FILE *open_comp_file(struct tc_shell *sh, const char *cmd)
{
	if (!cmd || !*cmd || strchr(cmd, '/') != NULL || strcmp(cmd, ".") == 0 ||
	    strcmp(cmd, "..") == 0)
		return NULL;

	char leaf[160];
	int ln = snprintf(leaf, sizeof(leaf), "%s.comp", cmd);
	if (ln <= 0 || (size_t)ln >= sizeof(leaf))
		return NULL;

	/* 1. $TAM_CLAM_COMPLETIONS_DIR */
	const char *env_dir = tc_var_get(&sh->vars, "TAM_CLAM_COMPLETIONS_DIR");
	if (env_dir && *env_dir) {
		char *p = tam_path_join(env_dir, leaf);
		if (p) {
			FILE *f = fopen(p, "r");
			free(p);
			if (f)
				return f;
		}
	}

	/* 2. XDG config dir: ~/.config/tamlinux/tam-clam/completions/<cmd>.comp */
	char *xdg_dir = tam_xdg_path(TAM_XDG_CONFIG, "tam-clam", "completions", false);
	if (xdg_dir) {
		char *p = tam_path_join(xdg_dir, leaf);
		free(xdg_dir);
		if (p) {
			FILE *f = fopen(p, "r");
			free(p);
			if (f)
				return f;
		}
	}

	/* 3 & 4. Relative to executable path (installed or in-tree build/). */
	if (sh->self_path[0]) {
		char base[TC_SELF_PATH_MAX];
		snprintf(base, sizeof(base), "%s", sh->self_path);
		char *sl = strrchr(base, '/');
		if (sl) {
			*sl = '\0';
			static const char *const rels[] = {
				"../share/tam-clam/completions",
				"../share/completions",
				"../../share/completions",
			};
			for (size_t i = 0; i < sizeof(rels) / sizeof(rels[0]); i++) {
				char full[TC_SELF_PATH_MAX];
				int fn = snprintf(full, sizeof(full), "%s/%s/%s",
						  base, rels[i], leaf);
				if (fn > 0 && (size_t)fn < sizeof(full)) {
					FILE *f = fopen(full, "r");
					if (f)
						return f;
				}
			}
		}
	}
	return NULL;
}

static bool complete_from_spec(struct tc_shell *sh, const char *cmd,
			       const char *tok, size_t tlen, int arg_pos,
			       struct tc_comp_list *cl)
{
	FILE *f = open_comp_file(sh, cmd);
	if (!f)
		return false;

	bool want_opt = (tlen > 0 && tok[0] == '-');
	bool want_sub = (!want_opt && arg_pos == 1);
	bool matched_any = false;

	char line[512];
	while (fgets(line, sizeof(line), f) != NULL && !cl->truncated) {
		char *p = line;
		while (*p == ' ' || *p == '\t')
			p++;
		if (*p == '#' || *p == '\n' || *p == '\0')
			continue;
		size_t ll = strlen(p);
		while (ll > 0 && (p[ll - 1] == '\n' || p[ll - 1] == '\r'))
			p[--ll] = '\0';

		bool is_opt = (strncmp(p, "opt ", 4) == 0 || strncmp(p, "opt\t", 4) == 0);
		bool is_sub = (strncmp(p, "sub ", 4) == 0 || strncmp(p, "sub\t", 4) == 0);
		if (!is_opt && !is_sub)
			continue;
		if (is_opt && !want_opt)
			continue;
		if (is_sub && !want_sub)
			continue;

		p += 4;
		while (*p == ' ' || *p == '\t')
			p++;
		char *w = p;
		while (*p && *p != ' ' && *p != '\t')
			p++;
		size_t wlen = (size_t)(p - w);
		if (wlen == 0)
			continue;
		char *desc = NULL;
		if (*p) {
			*p++ = '\0';
			while (*p == ' ' || *p == '\t')
				p++;
			if (*p)
				desc = p;
		}
		if (tlen == 0 || strncmp(w, tok, tlen) == 0) {
			(void)comp_add(cl, w, desc, true);
			matched_any = true;
		}
	}
	fclose(f);
	return matched_any;
}

/* End of the word the cursor is in: scan from the word's start with the
 * same quoting rules, stopping at the first unquoted separator after the
 * cursor. */
static size_t word_end_at(const char *buf, size_t len, size_t tok_start,
			  size_t cursor)
{
	bool sq = false, dq = false;
	size_t i = tok_start;
	while (i < len) {
		char c = buf[i];
		if (i >= cursor && !sq && !dq && is_sep(c))
			break;
		if (!sq && c == '\\') {
			i += 2;
			continue;
		}
		if (!dq && c == '\'')
			sq = !sq;
		else if (!sq && c == '"')
			dq = !dq;
		i++;
	}
	return i > len ? len : i;
}

/* With the cursor inside a word, the text after it (the suffix) stays. Keep
 * only the matches whose full form ends with that suffix, and cut it off
 * them, so accepting one completes the whole word. When none ends with it,
 * keep every match but insert at the cursor only: no closing quote, no
 * space. A truncated list is never narrowed, as dropped matches may fit. */
static void fit_suffix(struct tc_comp_list *cl, const char *suf, size_t slen)
{
	if (slen == 0 || cl->count == 0)
		return;
	size_t w = 0;
	if (!cl->truncated) {
		for (size_t i = 0; i < cl->count; i++) {
			struct tc_comp_item *it = &cl->items[i];
			size_t tl = strlen(it->text);
			size_t cut = it->close ? slen - 1 : slen;
			bool m = tl >= cut &&
				 memcmp(it->text + tl - cut, suf, cut) == 0 &&
				 (!it->close || suf[slen - 1] == it->close);
			if (!m)
				continue;
			if (w != i) {
				struct tc_comp_item tmp = cl->items[w];
				cl->items[w] = *it;
				*it = tmp;
			}
			w++;
		}
	}
	if (w == 0) {
		for (size_t i = 0; i < cl->count; i++) {
			cl->items[i].append_sp = false;
			cl->items[i].close = 0;
		}
		return;
	}
	for (size_t i = w; i < cl->count; i++) {
		free(cl->items[i].text);
		free(cl->items[i].desc);
	}
	cl->count = w;
	for (size_t i = 0; i < w; i++) {
		struct tc_comp_item *it = &cl->items[i];
		size_t cut = it->close ? slen - 1 : slen;
		it->text[strlen(it->text) - cut] = '\0';
		it->close = 0;
	}
	cl->suffix_len = slen;
}

static void comp_finish(struct tc_comp_list *cl, const char *buf, size_t len,
			size_t tok_start, size_t cursor)
{
	comp_sort_dedup(cl);
	size_t end = word_end_at(buf, len, tok_start, cursor);
	if (end > cursor)
		fit_suffix(cl, buf + cursor, end - cursor);
}

int tc_complete(struct tc_shell *sh, const char *buf, size_t len,
		size_t cursor, struct tc_comp_list *cl)
{
	tc_comp_list_init(cl);
	if (!sh || !buf)
		return 0;
	if (cursor > len)
		cursor = len;

	/* Find start of current simple command (after last ; | & ( { \n) and
	 * start of current token (respecting '\ '). */
	size_t cmd_start = 0;
	bool in_sq = false, in_dq = false;
	for (size_t i = 0; i < cursor; i++) {
		char c = buf[i];
		if (!in_sq && !in_dq && c == '\\' && i + 1 < cursor) {
			i++;
			continue;
		}
		if (!in_dq && c == '\'') {
			in_sq = !in_sq;
			continue;
		}
		if (!in_sq && c == '"') {
			in_dq = !in_dq;
			continue;
		}
		if (!in_sq && !in_dq &&
		    (c == ';' || c == '|' || c == '&' || c == '(' ||
		     (c == '{' && (i == 0 || buf[i - 1] != '$')) ||
		     c == '\n')) {
			cmd_start = i + 1;
		}
	}

	/* Scan tokens from cmd_start to cursor to determine arg_pos and cmd word. */
	size_t tok_start = cursor;
	size_t first_start = 0, first_end = 0;
	int arg_pos = 0;
	size_t pos = cmd_start;
	while (pos < cursor) {
		while (pos < cursor && (buf[pos] == ' ' || buf[pos] == '\t'))
			pos++;
		if (pos >= cursor)
			break;
		size_t ws = pos;
		bool sq = false, dq = false;
		while (pos < cursor) {
			char c = buf[pos];
			if (!sq && !dq && c == '\\' && pos + 1 < cursor) {
				pos += 2;
				continue;
			}
			if (!dq && c == '\'') {
				sq = !sq;
				pos++;
				continue;
			}
			if (!sq && c == '"') {
				dq = !dq;
				pos++;
				continue;
			}
			if (!sq && !dq && is_sep(c))
				break;
			pos++;
		}
		/* A separator that begins a token (')' of "$(cmd)x", '>' of
		 * ">file") is not a word: step over it, or the scan never
		 * advances and Tab hangs the shell. */
		if (pos == ws) {
			pos++;
			continue;
		}
		if (arg_pos == 0) {
			first_start = ws;
			first_end = pos;
		}
		if (pos == cursor) {
			tok_start = ws;
			break;
		}
		arg_pos++;
	}

	cl->tok_start = tok_start;
	cl->tok_end = cursor;
	const char *tok = buf + tok_start;
	size_t tlen = cursor - tok_start;

	/* 1. Variable completion ($VAR / ${VAR). */
	if (try_complete_var(sh, tok, tlen, tok_start, cl)) {
		comp_finish(cl, buf, len, tok_start, cursor);
		return 0;
	}

	/* 2. User-name completion (~user). */
	if (try_complete_user(tok, tlen, cl)) {
		comp_finish(cl, buf, len, tok_start, cursor);
		return 0;
	}

	/* 3. Command position (arg_pos == 0). */
	if (arg_pos == 0) {
		complete_commands(sh, tok, tlen, cl);
		comp_finish(cl, buf, len, tok_start, cursor);
		return 0;
	}

	/* 4. Argument position: extract command name. */
	char cmd[128] = {0};
	size_t clen = first_end > first_start ? first_end - first_start : 0;
	if (clen > 0 && clen < sizeof(cmd)) {
		memcpy(cmd, buf + first_start, clen);
		cmd[clen] = '\0';
		/* Use basename if command had a path (e.g. ./build/tam-clam). */
		const char *sl = strrchr(cmd, '/');
		if (sl && sl[1])
			memmove(cmd, sl + 1, strlen(sl + 1) + 1);
	}

	bool from_spec = false;
	if (cmd[0])
		from_spec = complete_from_spec(sh, cmd, tok, tlen, arg_pos, cl);

	/* 5. File / directory completion when no option/subcommand matched (or
	 *    non-option argument). */
	if (!from_spec || (tlen > 0 && tok[0] != '-')) {
		bool dirs_only = (strcmp(cmd, "cd") == 0);
		complete_files(sh, tok, tlen, dirs_only, false, cl);
	}

	comp_finish(cl, buf, len, tok_start, cursor);
	return 0;
}
