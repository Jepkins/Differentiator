#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "loader.h"
#include "communications.h"
#include "macro_helper.h"

#define CUR_C expr->buff.at(expr->curr)
#define CUR_P expr->curr

static void sntxerr(stream_t* expr, const char* msg);
static void expr_skip_whitespace(stream_t* expr);

static node_t* get_G(stream_t* expr);
static node_t* get_E(stream_t* expr);
static node_t* get_T(stream_t* expr);
static node_t* get_P(stream_t* expr);
static node_t* get_N(stream_t* expr);

node_t* load()
{
    stream_t* expr = get_expr();

    node_t* root = get_G(expr);

    stream_delete(expr);
    return root;
}

stream_t* get_expr()
{
    stream_t* expr = stream_new();

    printf("Enter expression...\n");
    int c = 0;
    size_t cnt = 0;
    while ((c = getc(stdin)) != '\n')
    {
        expr->buff.pushback((char)c);
        cnt++;
    }
    if (cnt == 0)
    {
        ERRMSG("Empty expression!");
    }
    expr->buff.pushback('\0');

    return expr;
}

static node_t* get_G(stream_t* expr)
{
    expr_skip_whitespace(expr);
    node_t* root = get_E(expr);
    expr_skip_whitespace(expr);
    if (CUR_C != '\0')
    {
        sntxerr(expr, "Expected '\\0'");
        delete_branch(root);
        return nullptr;
    }

    CUR_P++;
    return root;
}

static node_t* get_E(stream_t* expr)
{
    expr_skip_whitespace(expr);
    node_t* root = get_T(expr);
    expr_skip_whitespace(expr);
    while (CUR_C == '+' || CUR_C == '-')
    {
        char opr = CUR_C;
        CUR_P++;

    expr_skip_whitespace(expr);
        node_t* diff = get_T(expr);
        root = (opr == '+')
                ? new_fork(OPR, ADD, root, diff)
                : new_fork(OPR, SUB, root, diff);
    }
    return root;
}

static node_t* get_T(stream_t* expr)
{
    expr_skip_whitespace(expr);
    node_t* root = get_P(expr);
    expr_skip_whitespace(expr);
    while (CUR_C == '*' || CUR_C == '/')
    {
        char opr = CUR_C;
        CUR_P++;

    expr_skip_whitespace(expr);
        node_t* diff = get_P(expr);
        root = (opr == '*')
                ? new_fork(OPR, MUL, root, diff)
                : new_fork(OPR, DIV, root, diff);
    }
    return root;
}

static node_t* get_P(stream_t* expr)
{
    expr_skip_whitespace(expr);
    if (CUR_C == '(')
    {
        CUR_P++;
    expr_skip_whitespace(expr);
        node_t* root = get_E(expr);
    expr_skip_whitespace(expr);
        if (CUR_C != ')')
        {
            sntxerr(expr, "Expected ')'");
            delete_branch(root);
            return nullptr;
        }

        CUR_P++;
        return root;
    }
    else
    {
        return get_N(expr);
    }
}

static node_t* get_N(stream_t* expr)
{
    node_t* nd = new_node(VAL, 0);

    expr_skip_whitespace(expr);
    size_t old_p = CUR_P;
    while ('0' <= CUR_C && CUR_C <= '9')
    {
        nd->key.val = nd->key.val*10 + CUR_C - '0';
        CUR_P++;
    }

    if (CUR_P == old_p)
    {
        sntxerr(expr, "Expected number");
        free_node(nd);
        return nullptr;
    }

    return nd;
}

static void sntxerr(stream_t* expr, const char* msg)
{
    fprintf(stderr, "%s\n%*s <- here", msg, (int)expr->buff.size(), expr->buff.see(0));
}

static void expr_skip_whitespace(stream_t* expr)
{
    if (!expr)
    {
        ERRMSG("expr = nullptr");
    }
    while (CUR_P < expr->buff.size() && isspace(CUR_C))
    {
        CUR_P++;
    }
}
