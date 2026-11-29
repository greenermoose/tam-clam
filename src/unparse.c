/* SPDX-License-Identifier: GPL-3.0-or-later */
/* AST to shell source. Words keep their raw token text, so quoting and
 * expansions survive; the tree supplies the command structure. A here-
 * document body is written straight after the line holding its operator. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "tam-clam/shell.h"
#include "tam-clam/unparse.h"

#define TC_UNPARSE_DEPTH_MAX 256

#define W(c, s, n) do { \
	if (tc_write_all((c)->fd, (s), (n)) < 0) \
		return TC_UNPARSE_WRITE; \
} while (0)
#define WS(c, s) W(c, s, strlen(s))

struct hd_pending {
	const struct tc_redir *redir;
	struct hd_pending *next;
};

struct emit_ctx {
	int fd;
	struct hd_pending *hd_head;
	struct hd_pending *hd_tail;
};

static void ctx_finish(struct emit_ctx *c)
{
	struct hd_pending *hd = c->hd_head;
	while (hd) {
		struct hd_pending *next = hd->next;
		free(hd);
		hd = next;
	}
	c->hd_head = NULL;
	c->hd_tail = NULL;
}

static int ctx_add_hd(struct emit_ctx *c, const struct tc_redir *r)
{
	struct hd_pending *hd = malloc(sizeof(*hd));
	if (!hd)
		return TC_UNPARSE_UNSUPPORTED;
	hd->redir = r;
	hd->next = NULL;
	if (c->hd_tail)
		c->hd_tail->next = hd;
	else
		c->hd_head = hd;
	c->hd_tail = hd;
	return TC_UNPARSE_OK;
}

static int emit_indent(struct emit_ctx *c, unsigned indent)
{
	for (unsigned i = 0; i < indent; i++)
		WS(c, "\t");
	return TC_UNPARSE_OK;
}

/* Literal text inside a reconstructed here-document: protect characters
 * the shell would otherwise interpret there. */
static int emit_hd_text(struct emit_ctx *c, const char *s, size_t n)
{
	for (size_t i = 0; i < n; i++) {
		if (s[i] == '\\' || s[i] == '$' || s[i] == '`')
			WS(c, "\\");
		W(c, s + i, 1);
	}
	return TC_UNPARSE_OK;
}

static int emit_word(struct emit_ctx *c, const struct tc_word *w,
		     unsigned indent, unsigned depth);

static int emit_node(struct emit_ctx *c, const struct tc_node *n,
		     unsigned indent, unsigned depth);

static int emit_wparts(struct emit_ctx *c, const struct tc_wpart *wp,
		       unsigned indent, unsigned depth)
{
	if (depth > TC_UNPARSE_DEPTH_MAX)
		return TC_UNPARSE_UNSUPPORTED;
	for (; wp; wp = wp->next) {
		int r = TC_UNPARSE_OK;
		switch (wp->kind) {
		case TC_WPART_LITERAL:
		case TC_WPART_QUOTED:
			r = emit_hd_text(c, wp->text, wp->len);
			break;
		case TC_WPART_PARAM: {
			if (!wp->text)
				return TC_UNPARSE_UNSUPPORTED;
			const char *op = NULL;
			switch (wp->op) {
			case TC_PARAM_PLAIN: break;
			case TC_PARAM_LEN: op = "#"; break;
			case TC_PARAM_KEYS: op = "!"; break;
			case TC_PARAM_INDIRECT: op = "!"; break;
			case TC_PARAM_NAMES: op = "!"; break; /* suffix, not subscript */
			case TC_PARAM_USE_DEFAULT: op = wp->colon ? ":-" : "-"; break;
			case TC_PARAM_ASSIGN_DEFAULT: op = wp->colon ? ":=" : "="; break;
			case TC_PARAM_ERROR: op = wp->colon ? ":?" : "?"; break;
			case TC_PARAM_USE_ALT: op = wp->colon ? ":+" : "+"; break;
			case TC_PARAM_TRIM_SUFFIX_S: op = "%"; break;
			case TC_PARAM_TRIM_SUFFIX_L: op = "%%"; break;
			case TC_PARAM_TRIM_PREFIX_S: op = "#"; break;
			case TC_PARAM_TRIM_PREFIX_L: op = "##"; break;
			}
			bool braced = op != NULL;
			if (wp->sub_kind != TC_SUB_NONE)
				braced = true;
			if (braced)
				WS(c, "${");
			else
				WS(c, "$");
			if (op)
				WS(c, op);
			W(c, wp->text, wp->len);
			if (wp->op == TC_PARAM_NAMES) {
				if (wp->sub_kind == TC_SUB_AT)
					WS(c, "@");
				else if (wp->sub_kind == TC_SUB_STAR)
					WS(c, "*");
			} else if (wp->sub_kind == TC_SUB_AT)
				WS(c, "[@]");
			else if (wp->sub_kind == TC_SUB_STAR)
				WS(c, "[*]");
			else if (wp->sub_kind == TC_SUB_EXPR) {
				WS(c, "[");
				r = emit_wparts(c, wp->sub, indent, depth + 1);
				if (r != TC_UNPARSE_OK)
					return r;
				WS(c, "]");
			}
			if (wp->arg) {
				r = emit_wparts(c, wp->arg, indent, depth + 1);
				if (r != TC_UNPARSE_OK)
					return r;
			}
			if (braced)
				WS(c, "}");
			break;
		}
		case TC_WPART_CMDSUB:
			if (!wp->cmd)
				return TC_UNPARSE_UNSUPPORTED;
			WS(c, "$(");
			r = emit_node(c, wp->cmd, indent, depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			WS(c, ")");
			break;
		case TC_WPART_ARITH:
			WS(c, "$((");
			r = emit_wparts(c, wp->arg, indent, depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			WS(c, "))");
			break;
		case TC_WPART_PROCSUB_IN:
		case TC_WPART_PROCSUB_OUT:
			WS(c, wp->kind == TC_WPART_PROCSUB_IN ? "<(" : ">(");
			r = emit_wparts(c, wp->arg, indent, depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			WS(c, ")");
			break;
		default:
			return TC_UNPARSE_UNSUPPORTED;
		}
		if (r != TC_UNPARSE_OK)
			return r;
	}
	return TC_UNPARSE_OK;
}

static int emit_assign(struct emit_ctx *c, const struct tc_assign *a,
		       unsigned indent, unsigned depth)
{
	if (!a || !a->name || depth > TC_UNPARSE_DEPTH_MAX)
		return TC_UNPARSE_UNSUPPORTED;
	int r;
	WS(c, a->name);
	if (a->has_sub) {
		WS(c, "[");
		r = emit_wparts(c, a->sub, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, "]");
	}
	WS(c, a->append ? "+=" : "=");
	if (a->is_compound) {
		WS(c, "(");
		for (size_t i = 0; i < a->nitems; i++) {
			const struct tc_array_item *it = &a->items[i];
			if (i > 0)
				WS(c, " ");
			if (it->has_sub) {
				WS(c, "[");
				r = emit_wparts(c, it->sub, indent, depth + 1);
				if (r != TC_UNPARSE_OK)
					return r;
				WS(c, "]");
				WS(c, it->append ? "+=" : "=");
			}
			r = emit_word(c, &it->value, indent, depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		WS(c, ")");
		return TC_UNPARSE_OK;
	}
	if (!a->value.text)
		return TC_UNPARSE_UNSUPPORTED;
	W(c, a->value.text, a->value.len);
	return TC_UNPARSE_OK;
}

static int emit_word(struct emit_ctx *c, const struct tc_word *w,
		     unsigned indent, unsigned depth)
{
	if (!w || depth > TC_UNPARSE_DEPTH_MAX)
		return TC_UNPARSE_UNSUPPORTED;
	if (w->decl_assign)
		return emit_assign(c, w->decl_assign, indent, depth + 1);
	if (!w->text)
		return TC_UNPARSE_UNSUPPORTED;
	W(c, w->text, w->len);
	return TC_UNPARSE_OK;
}

static int emit_redir_head(struct emit_ctx *c, const struct tc_redir *r,
			   unsigned indent, unsigned depth)
{
	if (depth > TC_UNPARSE_DEPTH_MAX || !r)
		return TC_UNPARSE_UNSUPPORTED;
	if (r->fd >= 0) {
		char b[16];
		int n = snprintf(b, sizeof(b), "%d", r->fd);
		if (n < 0 || (size_t)n >= sizeof(b))
			return TC_UNPARSE_UNSUPPORTED;
		W(c, b, (size_t)n);
	}
	switch (r->kind) {
	case TC_REDIR_IN: WS(c, "<"); break;
	case TC_REDIR_OUT: WS(c, ">"); break;
	case TC_REDIR_CLOBBER: WS(c, ">|"); break;
	case TC_REDIR_APPEND: WS(c, ">>"); break;
	case TC_REDIR_RDWR: WS(c, "<>"); break;
	case TC_REDIR_DUP_IN: WS(c, "<&"); break;
	case TC_REDIR_DUP_OUT: WS(c, ">&"); break;
	case TC_REDIR_HEREDOC:
		WS(c, "<<");
		if (r->strip_tabs)
			WS(c, "-");
		break;
	default:
		return TC_UNPARSE_UNSUPPORTED;
	}
	int er = emit_word(c, &r->target, indent, depth + 1);
	if (er != TC_UNPARSE_OK)
		return er;
	if (r->kind == TC_REDIR_HEREDOC) {
		er = ctx_add_hd(c, r);
		if (er != TC_UNPARSE_OK)
			return er;
	}
	return TC_UNPARSE_OK;
}

/* The closing delimiter is the token text with its quotes removed. */
static int emit_delim(struct emit_ctx *c, const struct tc_word *w)
{
	if (!w)
		return TC_UNPARSE_UNSUPPORTED;
	if (!w->parts) {
		if (!w->text)
			return TC_UNPARSE_UNSUPPORTED;
		W(c, w->text, w->len);
		return TC_UNPARSE_OK;
	}
	for (const struct tc_wpart *wp = w->parts; wp; wp = wp->next) {
		if ((wp->kind != TC_WPART_LITERAL && wp->kind != TC_WPART_QUOTED) ||
		    !wp->text)
			return TC_UNPARSE_UNSUPPORTED;
		W(c, wp->text, wp->len);
	}
	return TC_UNPARSE_OK;
}

static int flush_line(struct emit_ctx *c, unsigned indent)
{
	(void)indent;
	WS(c, "\n");
	struct hd_pending *hd = c->hd_head;
	while (hd) {
		const struct tc_redir *r = hd->redir;
		if (r->heredoc_quoted) {
			W(c, r->heredoc_body, r->heredoc_len);
			if (r->heredoc_len == 0 ||
			    r->heredoc_body[r->heredoc_len - 1] != '\n')
				WS(c, "\n");
		} else {
			int r2 = emit_wparts(c, r->heredoc_parts, 0, 0);
			if (r2 != TC_UNPARSE_OK)
				return r2;
			/* Parsed body parts keep each line's trailing newline. */
			if (!r->heredoc_parts)
				WS(c, "\n");
		}
		int r2 = emit_delim(c, &r->target);
		if (r2 != TC_UNPARSE_OK)
			return r2;
		WS(c, "\n");
		hd = hd->next;
	}
	ctx_finish(c);
	return TC_UNPARSE_OK;
}

static int emit_line(struct emit_ctx *c, const struct tc_node *n,
		     unsigned indent, unsigned depth)
{
	int r = emit_indent(c, indent);
	if (r != TC_UNPARSE_OK)
		return r;
	r = emit_node(c, n, indent, depth);
	if (r != TC_UNPARSE_OK)
		return r;
	return flush_line(c, indent);
}

static int emit_cond_expr(struct emit_ctx *c, const struct tc_cond_expr *e,
			  unsigned indent, unsigned depth)
{
	if (!e || depth > TC_UNPARSE_DEPTH_MAX)
		return TC_UNPARSE_UNSUPPORTED;
	int r;
	switch (e->kind) {
	case TC_COND_OR:
	case TC_COND_AND:
		if (e->kind == TC_COND_OR && e->lhs &&
		    e->lhs->kind == TC_COND_AND)
			WS(c, "(");
		r = emit_cond_expr(c, e->lhs, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		if (e->kind == TC_COND_OR && e->lhs &&
		    e->lhs->kind == TC_COND_AND)
			WS(c, ")");
		WS(c, e->kind == TC_COND_OR ? " || " : " && ");
		if (e->kind == TC_COND_AND && e->rhs &&
		    e->rhs->kind == TC_COND_OR)
			WS(c, "(");
		r = emit_cond_expr(c, e->rhs, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		if (e->kind == TC_COND_AND && e->rhs &&
		    e->rhs->kind == TC_COND_OR)
			WS(c, ")");
		return TC_UNPARSE_OK;
	case TC_COND_NOT:
		WS(c, "! ");
		return emit_cond_expr(c, e->lhs, indent, depth + 1);
	case TC_COND_UNARY:
		if (!e->op)
			return TC_UNPARSE_UNSUPPORTED;
		WS(c, e->op);
		WS(c, " ");
		return emit_word(c, &e->w1, indent, depth + 1);
	case TC_COND_BINARY:
		if (!e->op)
			return TC_UNPARSE_UNSUPPORTED;
		r = emit_word(c, &e->w1, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, " ");
		WS(c, e->op);
		WS(c, " ");
		return emit_word(c, &e->w2, indent, depth + 1);
	case TC_COND_WORD:
		return emit_word(c, &e->w1, indent, depth + 1);
	default:
		return TC_UNPARSE_UNSUPPORTED;
	}
}

static int emit_node(struct emit_ctx *c, const struct tc_node *n,
		     unsigned indent, unsigned depth)
{
	if (!n || depth > TC_UNPARSE_DEPTH_MAX)
		return TC_UNPARSE_UNSUPPORTED;
	int r;
	switch (n->kind) {
	case TC_NODE_SIMPLE: {
		bool first = true;
		for (size_t i = 0; i < n->u.simple.nassigns; i++) {
			if (!first)
				WS(c, " ");
			r = emit_assign(c, &n->u.simple.assigns[i], indent,
					depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			first = false;
		}
		for (size_t i = 0; i < n->u.simple.nwords; i++) {
			if (!first)
				WS(c, " ");
			r = emit_word(c, &n->u.simple.words[i], indent,
				      depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			first = false;
		}
		for (size_t i = 0; i < n->u.simple.nredirs; i++) {
			if (!first)
				WS(c, " ");
			r = emit_redir_head(c, &n->u.simple.redirs[i], indent,
					    depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			first = false;
		}
		return TC_UNPARSE_OK;
	}
	case TC_NODE_PIPELINE:
		if (n->u.pipeline.bang)
			WS(c, "! ");
		for (size_t i = 0; i < n->u.pipeline.ncmds; i++) {
			if (i > 0)
				WS(c, " | ");
			r = emit_node(c, n->u.pipeline.cmds[i], indent,
				      depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		return TC_UNPARSE_OK;
	case TC_NODE_AND_OR:
		for (size_t i = 0; i < n->u.and_or.nitems; i++) {
			if (i > 0)
				WS(c, n->u.and_or.items[i].op == TC_ANDOR_AND
					    ? " && " : " || ");
			r = emit_node(c, n->u.and_or.items[i].cmd, indent,
				      depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		return TC_UNPARSE_OK;
	case TC_NODE_SEQ:
		if (n->u.seq.first) {
			r = emit_node(c, n->u.seq.first, indent, depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			r = flush_line(c, indent);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		if (n->u.seq.rest) {
			r = emit_indent(c, indent);
			if (r != TC_UNPARSE_OK)
				return r;
			return emit_node(c, n->u.seq.rest, indent, depth + 1);
		}
		return TC_UNPARSE_OK;
	case TC_NODE_REDIR:
		if (!n->u.redir.child)
			return TC_UNPARSE_UNSUPPORTED;
		r = emit_node(c, n->u.redir.child, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		for (size_t i = 0; i < n->u.redir.nredirs; i++) {
			WS(c, " ");
			r = emit_redir_head(c, &n->u.redir.redirs[i], indent,
					    depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		return TC_UNPARSE_OK;
	case TC_NODE_GROUP:
	case TC_NODE_SUBSHELL: {
		WS(c, n->kind == TC_NODE_GROUP ? "{" : "(");
		WS(c, "\n");
		if (n->u.group.body) {
			r = emit_line(c, n->u.group.body, indent + 1, depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		r = emit_indent(c, indent);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, n->kind == TC_NODE_GROUP ? "}" : ")");
		return TC_UNPARSE_OK;
	}
	case TC_NODE_IF:
		for (size_t i = 0; i < n->u.if_cmd.nbranches; i++) {
			const struct tc_if_branch *b = &n->u.if_cmd.branches[i];
			if (i > 0) {
				r = emit_indent(c, indent);
				if (r != TC_UNPARSE_OK)
					return r;
			}
			WS(c, i == 0 ? "if " : "elif ");
			r = emit_node(c, b->cond, indent, depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			WS(c, "; then");
			r = flush_line(c, indent);
			if (r != TC_UNPARSE_OK)
				return r;
			if (b->body) {
				r = emit_line(c, b->body, indent + 1, depth + 1);
				if (r != TC_UNPARSE_OK)
					return r;
			}
		}
		if (n->u.if_cmd.else_body) {
			r = emit_indent(c, indent);
			if (r != TC_UNPARSE_OK)
				return r;
			WS(c, "else");
			r = flush_line(c, indent);
			if (r != TC_UNPARSE_OK)
				return r;
			r = emit_line(c, n->u.if_cmd.else_body, indent + 1,
				      depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		r = emit_indent(c, indent);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, "fi");
		return TC_UNPARSE_OK;
	case TC_NODE_LOOP:
		WS(c, n->u.loop.until ? "until " : "while ");
		r = emit_node(c, n->u.loop.cond, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, "; do");
		r = flush_line(c, indent);
		if (r != TC_UNPARSE_OK)
			return r;
		if (n->u.loop.body) {
			r = emit_line(c, n->u.loop.body, indent + 1, depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		r = emit_indent(c, indent);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, "done");
		return TC_UNPARSE_OK;
	case TC_NODE_FOR:
		WS(c, "for ");
		WS(c, n->u.for_cmd.name);
		if (n->u.for_cmd.has_in) {
			WS(c, " in");
			for (size_t i = 0; i < n->u.for_cmd.nwords; i++) {
				WS(c, " ");
				r = emit_word(c, &n->u.for_cmd.words[i], indent,
					      depth + 1);
				if (r != TC_UNPARSE_OK)
					return r;
			}
		}
		WS(c, "; do");
		r = flush_line(c, indent);
		if (r != TC_UNPARSE_OK)
			return r;
		if (n->u.for_cmd.body) {
			r = emit_line(c, n->u.for_cmd.body, indent + 1,
				      depth + 1);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		r = emit_indent(c, indent);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, "done");
		return TC_UNPARSE_OK;
	case TC_NODE_CASE:
		WS(c, "case ");
		r = emit_word(c, &n->u.case_cmd.word, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, " in");
		r = flush_line(c, indent);
		if (r != TC_UNPARSE_OK)
			return r;
		for (size_t i = 0; i < n->u.case_cmd.nitems; i++) {
			const struct tc_case_item *it = &n->u.case_cmd.items[i];
			r = emit_indent(c, indent + 1);
			if (r != TC_UNPARSE_OK)
				return r;
			for (size_t j = 0; j < it->npatterns; j++) {
				if (j > 0)
					WS(c, " | ");
				r = emit_word(c, &it->patterns[j], indent,
					      depth + 1);
				if (r != TC_UNPARSE_OK)
					return r;
			}
			WS(c, ")");
			if (it->body) {
				WS(c, "\n");
				r = emit_line(c, it->body, indent + 2,
					      depth + 1);
				if (r != TC_UNPARSE_OK)
					return r;
				r = emit_indent(c, indent + 2);
				if (r != TC_UNPARSE_OK)
					return r;
			}
			WS(c, ";;");
			r = flush_line(c, indent);
			if (r != TC_UNPARSE_OK)
				return r;
		}
		r = emit_indent(c, indent);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, "esac");
		return TC_UNPARSE_OK;
	case TC_NODE_FUNCDEF:
		WS(c, n->u.funcdef.name);
		WS(c, "() ");
		if (!n->u.funcdef.body)
			return TC_UNPARSE_UNSUPPORTED;
		return emit_node(c, n->u.funcdef.body, indent, depth + 1);
	case TC_NODE_BG:
		r = emit_node(c, n->u.bg.child, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, " &");
		return TC_UNPARSE_OK;
	case TC_NODE_COND:
		WS(c, "[[ ");
		r = emit_cond_expr(c, n->u.cond.expr, indent, depth + 1);
		if (r != TC_UNPARSE_OK)
			return r;
		WS(c, " ]]");
		return TC_UNPARSE_OK;
	default:
		return TC_UNPARSE_UNSUPPORTED;
	}
}

int tc_unparse_func(int fd, const char *name, const struct tc_node *body)
{
	if (!name || !body || !*name)
		return TC_UNPARSE_UNSUPPORTED;
	struct emit_ctx c;
	c.fd = fd;
	c.hd_head = NULL;
	c.hd_tail = NULL;

	WS(&c, name);
	WS(&c, "() ");
	int r = emit_node(&c, body, 0, 0);
	if (r == TC_UNPARSE_OK)
		r = flush_line(&c, 0);
	ctx_finish(&c);
	return r;
}
