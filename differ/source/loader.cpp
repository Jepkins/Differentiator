#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "math.h"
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
static node_t* get_F(stream_t* expr);
static node_t* get_V(stream_t* expr);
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
        node_t* scnd = get_T(expr);
        root = (opr == '+')
                ? new_fork(OPR, ADD, root, scnd)
                : new_fork(OPR, SUB, root, scnd);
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
        node_t* scnd = get_P(expr);
        root = (opr == '*')
                ? new_fork(OPR, MUL, root, scnd)
                : new_fork(OPR, DIV, root, scnd);
    }
    return root;
}

static node_t* get_P(stream_t* expr)
{
    node_t* ret = nullptr;
    bool has_min = false;

    expr_skip_whitespace(expr);
    if (CUR_C == '-')
    {
        has_min = true;
        CUR_P++;
    }

    expr_skip_whitespace(expr);
    if (CUR_C == '(')
    {
        CUR_P++;

        expr_skip_whitespace(expr);
        ret = get_E(expr);

        expr_skip_whitespace(expr);
        if (CUR_C != ')')
        {
            sntxerr(expr, "Expected ')'");
            delete_branch(ret);
            return nullptr;
        }

        CUR_P++;
    }
    else if ((ret = get_F(expr)))
    {
        expr_skip_whitespace(expr);
        if (CUR_C != '(')
        {
            sntxerr(expr, "Expected '('");
            delete_branch(ret);
            return nullptr;
        }
        CUR_P++;

        expr_skip_whitespace(expr);
        ret->left = get_P(expr); // arg

        expr_skip_whitespace(expr);
        if (CUR_C != ')')
        {
            sntxerr(expr, "Expected ')'");
            delete_branch(ret);
            return nullptr;
        }
        CUR_P++;
    }
    else if ((ret = get_V(expr)))
    {
        ;
    }
    else if ((ret = get_N(expr)))
    {
        ;
    }
    else
    {
        sntxerr(expr, "Expected primary expression");
        return nullptr;
    }

    expr_skip_whitespace(expr);
    if (CUR_C == '^')
    {
        CUR_P++;
        expr_skip_whitespace(expr);
        ret = new_fork(OPR, POW, ret, get_P(expr));
    }
    
    if (has_min)
    {
        ret = new_fork(OPR, MIN, ret);
    }

    return ret;
}

static node_t* get_F(stream_t* expr)
{
    node_t* nd = new_node(OPR);

    expr_skip_whitespace(expr);
    size_t old_p = CUR_P;
    for (size_t i = 0; i < sizeof(expr_funcs_list)/sizeof(*expr_funcs_list); i++)
    {
        if (strncmp(expr->buff.see(CUR_P),
                    expr_funcs_list[i].name,
                    std::min(expr->buff.size() - CUR_P, strlen(expr_funcs_list[i].name))) == 0)
        {
            nd->key.opr = expr_funcs_list[i].num;
            CUR_P += strlen(expr_funcs_list[i].name);
            break;
        }
    }

    if (CUR_P == old_p)
    {
        free_node(nd);
        return nullptr;
    }

    return nd;
}

static node_t* get_V(stream_t* expr)
{
    node_t* nd = new_node(VAR);

    expr_skip_whitespace(expr);
    size_t old_p = CUR_P;
    for (size_t i = 0; i < sizeof(expr_vars_list)/sizeof(*expr_vars_list); i++)
    {
        if (strncmp(expr->buff.see(CUR_P),
                    expr_vars_list[i].name,
                    std::min(expr->buff.size() - CUR_P, strlen(expr_vars_list[i].name))) == 0)
        {
            nd->key.var = expr_vars_list[i].num;
            CUR_P += strlen(expr_vars_list[i].name);
            break;
        }
    }

    if (CUR_P == old_p)
    {
        free_node(nd);
        return nullptr;
    }

    return nd;
}

static node_t* get_N(stream_t* expr)
{
    node_t* nd = new_node(VAL);

    expr_skip_whitespace(expr);
    size_t old_p = CUR_P;
    while ('0' <= CUR_C && CUR_C <= '9')
    {
        nd->key.val = nd->key.val*10 + CUR_C - '0';
        CUR_P++;
    }

    if (CUR_P == old_p)
    {
        free_node(nd);
        return nullptr;
    }

    return nd;
}

static void sntxerr(stream_t* expr, const char* msg)
{
    if (expr->err_num)
        return;

    expr->err_num = true;
    fprintf(stderr, "Syntax error: %s\n\t%.*s <- here\n", msg, (int)CUR_P, expr->buff.see(0));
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
