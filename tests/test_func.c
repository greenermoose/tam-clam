/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "check.h"
#include "tam-clam/input.h"
#include "tam-clam/parse.h"
#include "tam-clam/unparse.h"

/* Capture a printed function into buf; return the bytes written. */
static int capture_func(const char *name, const struct tc_func *fn,
			char *buf, size_t cap)
{
	int fds[2];
	if (pipe(fds) != 0)
		return -1;
	int r = tc_unparse_func(fds[1], name, fn->body);
	close(fds[1]);
	if (r != TC_UNPARSE_OK) {
		close(fds[0]);
		return -1;
	}
	size_t n = 0;
	for (;;) {
		ssize_t got = read(fds[0], buf + n, cap - 1 - n);
		if (got < 0) {
			close(fds[0]);
			return -1;
		}
		if (got == 0)
			break;
		n += (size_t)got;
		if (n >= cap - 1)
			break;
	}
	close(fds[0]);
	buf[n] = '\0';
	return (int)n;
}

int main(void)
{
	struct tc_shell sh;
	struct tc_input in;
	struct tc_parser p;
	struct tc_node *n = NULL;

	tc_shell_init(&sh, "test");

	/* Parse a function definition, store it, reset the command arena, and
	 * verify the cloned AST survives independently. */
	const char *src = "greet() { echo hello; if true; then echo ok; fi; }\n";
	tc_input_from_string(&in, src, strlen(src));
	CHECK(tc_parser_init(&p, &sh, &in) == TC_OK);
	CHECK(tc_parse_next(&p, &n) == TC_OK && n && n->kind == TC_NODE_FUNCDEF);
	CHECK(strcmp(n->u.funcdef.name, "greet") == 0);
	CHECK(tc_func_define(&sh.funcs, n->u.funcdef.name, n->u.funcdef.body) == 0);
	tc_parser_finish(&p);
	tc_arena_reset(&sh.arena);

	struct tc_func *fn = tc_func_find(&sh.funcs, "greet");
	CHECK(fn != NULL);
	CHECK(fn->body != NULL && fn->body->kind == TC_NODE_GROUP);
	CHECK(fn->refcount == 1);

	/* Holding an extra ref keeps the old definition alive across overwrite. */
	tc_func_ref(fn);
	CHECK(fn->refcount == 2);

	const char *src2 = "greet() { echo replaced; }\n";
	tc_input_from_string(&in, src2, strlen(src2));
	CHECK(tc_parser_init(&p, &sh, &in) == TC_OK);
	CHECK(tc_parse_next(&p, &n) == TC_OK && n && n->kind == TC_NODE_FUNCDEF);
	CHECK(tc_func_define(&sh.funcs, n->u.funcdef.name, n->u.funcdef.body) == 0);
	tc_parser_finish(&p);
	tc_arena_reset(&sh.arena);

	struct tc_func *fn2 = tc_func_find(&sh.funcs, "greet");
	CHECK(fn2 != NULL && fn2 != fn);
	CHECK(fn->refcount == 1);
	CHECK(fn->body->kind == TC_NODE_GROUP);
	tc_func_unref(fn);

	/* A printed function is reparseable shell source. */
	char printed[512];
	int pn = capture_func("greet", fn2, printed, sizeof(printed));
	CHECK(pn > 0);
	CHECK(strcmp(printed, "greet() {\n\techo replaced\n}\n") == 0);
	tc_input_from_string(&in, printed, (size_t)pn);
	CHECK(tc_parser_init(&p, &sh, &in) == TC_OK);
	CHECK(tc_parse_next(&p, &n) == TC_OK && n &&
	      n->kind == TC_NODE_FUNCDEF);
	CHECK(strcmp(n->u.funcdef.name, "greet") == 0);
	tc_parser_finish(&p);
	tc_arena_reset(&sh.arena);
	CHECK(tc_unparse_func(STDOUT_FILENO, "x", NULL) ==
	      TC_UNPARSE_UNSUPPORTED);

	/* Unset removes from table; lookup returns NULL. */
	tc_func_unset(&sh.funcs, "greet");
	CHECK(tc_func_find(&sh.funcs, "greet") == NULL);

	/* Arena mark/rewind reclaims scratch allocations without disturbing
	 * earlier data. */
	char *keep = tc_arena_strndup(&sh.arena, "keep", 4);
	CHECK(keep != NULL);
	struct tc_arena_mark m = tc_arena_mark(&sh.arena);
	char *scratch = tc_arena_alloc(&sh.arena, 32768);
	CHECK(scratch != NULL);
	size_t big_total = sh.arena.total;
	tc_arena_rewind(&sh.arena, m);
	CHECK(sh.arena.total < big_total);
	CHECK(strcmp(keep, "keep") == 0);

	tc_shell_finish(&sh);
	CHECK_DONE("test_func");
}
