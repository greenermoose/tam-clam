/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Render a stored function body as shell source that tam-clam can parse
 * again. Every construct must come back exactly; unsupported input is
 * refused, never approximated. */
#ifndef TAM_CLAM_UNPARSE_H
#define TAM_CLAM_UNPARSE_H

#include <stdlib.h>

#include "tam-clam/ast.h"

enum tc_unparse_result {
	TC_UNPARSE_OK = 0,
	TC_UNPARSE_WRITE = -1,   /* write failure; errno is set */
	TC_UNPARSE_UNSUPPORTED = -2, /* cannot be printed exactly */
};

/* Write "name() <body>" for fd. 0 on success, a tc_unparse_result on error. */
int tc_unparse_func(int fd, const char *name, const struct tc_node *body);

#endif
