/* SPDX-License-Identifier: GPL-3.0-or-later */
/* POSIX shell options: -a/-b/-C/-e/-f/-h/-m/-n/-u/-v/-x and -o options. */
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "tam-clam/options.h"
#include "tam-clam/shell.h"

static bool is_deferred_name(const char *name)
{
	return strcmp(name, "vi") == 0 ||
	       strcmp(name, "emacs") == 0;
}

enum tc_opt_res tc_opt_set_char(struct tc_shell *sh, char c, bool enable)
{
	switch (c) {
	case 'a': sh->opt_allexport = enable; return TC_OPT_OK;
	case 'b': sh->opt_notify = enable;    return TC_OPT_OK;
	case 'C': sh->opt_noclobber = enable; return TC_OPT_OK;
	case 'e': sh->opt_errexit = enable;   return TC_OPT_OK;
	case 'f': sh->opt_noglob = enable;    return TC_OPT_OK;
	case 'h': sh->opt_hashall = enable;   return TC_OPT_OK;
	case 'm': sh->opt_monitor = enable;   return TC_OPT_OK;
	case 'n': sh->opt_noexec = enable;    return TC_OPT_OK;
	case 'u': sh->opt_nounset = enable;   return TC_OPT_OK;
	case 'v': sh->opt_verbose = enable;   return TC_OPT_OK;
	case 'x': sh->opt_xtrace = enable;    return TC_OPT_OK;
	default:
		return TC_OPT_INVALID;
	}
}

enum tc_opt_res tc_opt_set_name(struct tc_shell *sh, const char *name,
				bool enable)
{
	if (strcmp(name, "allexport") == 0) {
		sh->opt_allexport = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "errexit") == 0) {
		sh->opt_errexit = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "hashall") == 0) {
		sh->opt_hashall = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "ignoreeof") == 0) {
		sh->opt_ignoreeof = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "monitor") == 0) {
		sh->opt_monitor = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "noclobber") == 0) {
		sh->opt_noclobber = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "noexec") == 0) {
		sh->opt_noexec = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "noglob") == 0) {
		sh->opt_noglob = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "notify") == 0) {
		sh->opt_notify = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "nounset") == 0) {
		sh->opt_nounset = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "pipefail") == 0) {
		sh->opt_pipefail = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "globstar") == 0) {
		sh->opt_globstar = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "strict_errexit") == 0) {
		sh->opt_strict_errexit = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "command_sub_errexit") == 0) {
		sh->opt_command_sub_errexit = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "simple_word_eval") == 0) {
		sh->opt_simple_word_eval = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "strict_argv") == 0) {
		sh->opt_strict_argv = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "strict") == 0) {
		sh->opt_errexit = enable;
		sh->opt_nounset = enable;
		sh->opt_pipefail = enable;
		sh->opt_strict_errexit = enable;
		sh->opt_command_sub_errexit = enable;
		sh->opt_simple_word_eval = enable;
		sh->opt_strict_argv = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "verbose") == 0) {
		sh->opt_verbose = enable;
		return TC_OPT_OK;
	}
	if (strcmp(name, "xtrace") == 0) {
		sh->opt_xtrace = enable;
		return TC_OPT_OK;
	}
	return is_deferred_name(name) ? TC_OPT_DEFERRED : TC_OPT_INVALID;
}

bool tc_opt_get_name(const struct tc_shell *sh, const char *name, bool *valid)
{
	if (valid)
		*valid = true;
	if (strcmp(name, "allexport") == 0) return sh->opt_allexport;
	if (strcmp(name, "errexit") == 0)   return sh->opt_errexit;
	if (strcmp(name, "hashall") == 0)   return sh->opt_hashall;
	if (strcmp(name, "ignoreeof") == 0) return sh->opt_ignoreeof;
	if (strcmp(name, "monitor") == 0)   return sh->opt_monitor;
	if (strcmp(name, "noclobber") == 0) return sh->opt_noclobber;
	if (strcmp(name, "noexec") == 0)    return sh->opt_noexec;
	if (strcmp(name, "noglob") == 0)    return sh->opt_noglob;
	if (strcmp(name, "notify") == 0)    return sh->opt_notify;
	if (strcmp(name, "nounset") == 0)   return sh->opt_nounset;
	if (strcmp(name, "pipefail") == 0)  return sh->opt_pipefail;
	if (strcmp(name, "globstar") == 0)  return sh->opt_globstar;
	if (strcmp(name, "strict_errexit") == 0) return sh->opt_strict_errexit;
	if (strcmp(name, "command_sub_errexit") == 0) return sh->opt_command_sub_errexit;
	if (strcmp(name, "simple_word_eval") == 0) return sh->opt_simple_word_eval;
	if (strcmp(name, "strict_argv") == 0) return sh->opt_strict_argv;
	if (strcmp(name, "strict") == 0) {
		return sh->opt_errexit && sh->opt_nounset && sh->opt_pipefail &&
		       sh->opt_strict_errexit && sh->opt_command_sub_errexit &&
		       sh->opt_simple_word_eval && sh->opt_strict_argv;
	}
	if (strcmp(name, "verbose") == 0)   return sh->opt_verbose;
	if (strcmp(name, "xtrace") == 0)    return sh->opt_xtrace;
	if (valid)
		*valid = false;
	return false;
}

int tc_opt_print(const struct tc_shell *sh, bool reusable, unsigned long line)
{
	static const char *const names[] = {
		"allexport", "command_sub_errexit", "errexit", "globstar",
		"hashall", "ignoreeof", "monitor", "noclobber", "noexec",
		"noglob", "notify", "nounset", "pipefail", "simple_word_eval",
		"strict_argv", "strict_errexit", "verbose", "xtrace",
	};
	const bool vals[] = {
		sh->opt_allexport, sh->opt_command_sub_errexit, sh->opt_errexit,
		sh->opt_globstar, sh->opt_hashall, sh->opt_ignoreeof,
		sh->opt_monitor, sh->opt_noclobber, sh->opt_noexec,
		sh->opt_noglob, sh->opt_notify, sh->opt_nounset,
		sh->opt_pipefail, sh->opt_simple_word_eval, sh->opt_strict_argv,
		sh->opt_strict_errexit, sh->opt_verbose, sh->opt_xtrace,
	};
	char buf[128];
	for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
		int n;
		if (reusable)
			n = snprintf(buf, sizeof(buf), "set %co %s\n",
				     vals[i] ? '-' : '+', names[i]);
		else
			n = snprintf(buf, sizeof(buf), "%-16s%s\n",
				     names[i], vals[i] ? "on" : "off");
		if (n < 0 || tc_write_all(STDOUT_FILENO, buf, (size_t)n) < 0) {
			tc_error(sh, line, "set: write error: %s", strerror(errno));
			return 1;
		}
	}
	return 0;
}

size_t tc_opt_format_flags(const struct tc_shell *sh, char *buf, size_t cap)
{
	if (cap == 0)
		return 0;
	size_t n = 0;
	if (sh->opt_allexport && n + 1 < cap) buf[n++] = 'a';
	if (sh->opt_notify    && n + 1 < cap) buf[n++] = 'b';
	if (sh->opt_noclobber && n + 1 < cap) buf[n++] = 'C';
	if (sh->opt_errexit   && n + 1 < cap) buf[n++] = 'e';
	if (sh->opt_noglob    && n + 1 < cap) buf[n++] = 'f';
	if (sh->opt_hashall   && n + 1 < cap) buf[n++] = 'h';
	if (sh->interactive   && n + 1 < cap) buf[n++] = 'i';
	if (sh->opt_monitor   && n + 1 < cap) buf[n++] = 'm';
	if (sh->opt_noexec    && n + 1 < cap) buf[n++] = 'n';
	if (sh->opt_nounset   && n + 1 < cap) buf[n++] = 'u';
	if (sh->opt_verbose   && n + 1 < cap) buf[n++] = 'v';
	if (sh->opt_xtrace    && n + 1 < cap) buf[n++] = 'x';
	buf[n] = '\0';
	return n;
}
