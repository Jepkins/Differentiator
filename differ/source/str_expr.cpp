#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "math.h"
#include "loader.h"
#include "macro_helper.h"
#include "str_expr.h"

static node_t* get_E(stream_t* expr);
static node_t* get_T(stream_t* expr);
static node_t* get_P(stream_t* expr);
static node_t* get_F(stream_t* expr);
static node_t* get_V(stream_t* expr);
static node_t* get_N(stream_t* expr);

typedef enum {
    E_LVL,
    T_LVL,
    P_LVL
} expr_level_t;

static void subtree_to_expr(node_t* root, stream_t* str, expr_level_t lvl = E_LVL);
static void subtree_to_expr_opr(node_t* root, stream_t* str, expr_level_t lvl = E_LVL);

static expr_level_t get_lvl(opr_num_t opr);

#define MAXTOKLEN 100

#define CUR_C expr->buff.at(expr->curr)
#define CUR_P expr->curr

node_t* expr_to_tree(stream_t* expr)
{
    get_W(expr);
    node_t* root = get_E(expr);

    get_W(expr);
    if (CUR_C != '\0')
    {
        sntxerr(expr, "Expected '\\0'");
        delete_branch(root);
        return nullptr;
    }

    CUR_P++;
    return root;
}

node_t* get_E(stream_t* expr)
{
    get_W(expr);
    node_t* root = get_T(expr);
    if (!root)
    {
        return nullptr;
    }

    get_W(expr);
    while (CUR_C == '+' || CUR_C == '-')
    {
        char opr = CUR_C;
        CUR_P++;

        get_W(expr);
        node_t* scnd = get_T(expr);
        if (!scnd)
        {
            delete_branch(root);
            return nullptr;
        }

        root = (opr == '+')
                ? new_fork(OPR, ADD, root, scnd)
                : new_fork(OPR, SUB, root, scnd);
    }
    return root;
}

node_t* get_T(stream_t* expr)
{
    get_W(expr);
    node_t* root = get_P(expr);
    if (!root)
    {
        return nullptr;
    }

    get_W(expr);
    while (CUR_C == '*' || CUR_C == '/')
    {
        char opr = CUR_C;
        CUR_P++;

        get_W(expr);
        node_t* scnd = get_P(expr);
        if (!scnd)
        {
            delete_branch(root);
            return nullptr;
        }

        root = (opr == '*')
                ? new_fork(OPR, MUL, root, scnd)
                : new_fork(OPR, DIV, root, scnd);
    }
    return root;
}

node_t* get_P(stream_t* expr)
{
    node_t* ret = nullptr;
    bool has_min = false;

    get_W(expr);
    if (CUR_C == '-')
    {
        has_min = true;
        CUR_P++;
    }

    get_W(expr);
    if (CUR_C == '(')
    {
        CUR_P++;

        get_W(expr);
        ret = get_E(expr);
        if (!ret)
        {
            return nullptr;
        }

        get_W(expr);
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
        get_W(expr);
        if (CUR_C != '(')
        {
            sntxerr(expr, "Expected '('");
            delete_branch(ret);
            return nullptr;
        }
        CUR_P++;

        get_W(expr);
        ret->left = get_E(expr); // arg
        if (!ret->left)
        {
            delete_branch(ret);
            return nullptr;
        }

        get_W(expr);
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

    get_W(expr);
    if (CUR_C == '^')
    {
        CUR_P++;

        get_W(expr);
        ret = new_fork(OPR, POW, ret, get_P(expr));
        if (!ret->right)
        {
            delete_branch(ret);
            return nullptr;
        }
    }

    if (has_min)
    {
        ret = new_fork(OPR, MIN, ret);
    }

    return ret;
}

node_t* get_F(stream_t* expr)
{
    node_t* nd = new_node(OPR);

    get_W(expr);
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

node_t* get_V(stream_t* expr)
{
    node_t* nd = new_node(VAR);

    get_W(expr);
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

node_t* get_N(stream_t* expr)
{
    node_t* nd = new_node(VAL);

    get_W(expr);
    size_t old_p = CUR_P;
    while ('0' <= CUR_C && CUR_C <= '9')
    {
        nd->key.val = nd->key.val * 10 + CUR_C - '0';
        CUR_P++;
    }

    if (CUR_P == old_p)
    {
        free_node(nd);
        return nullptr;
    }

    return nd;
}

void sntxerr(stream_t* expr, const char* msg)
{
    if (expr->err_num)
        return;

    expr->err_num = true;
    fprintf(stderr, "Syntax error: %s\n\t%.*s <- here\n", msg, (int)CUR_P, expr->buff.see(0));
}

void get_W(stream_t* expr)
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

stream_t* tree_to_expr(node_t* root)
{
    if (!root)
    {
        ERRMSG("root = nullptr");
    }
    stream_t* str = stream_new();

    subtree_to_expr(root, str, E_LVL);
    str->buff.pushback('\0');

    return str;
}

static void subtree_to_expr(node_t* root, stream_t* str, expr_level_t lvl)
{
    if (!root)
        return;

    char buff[MAXTOKLEN+1];
    const char* name = nullptr;

    switch (root->type)
    {
    case VAL:
        sprintf(buff, "%lg", root->key.val);
        str->buff.pushrange(buff, strnlen(buff, MAXTOKLEN));
        break;

    case VAR:
        name = var_num_to_name(root->key.var);
        str->buff.pushrange(name, strlen(name));
        break;

    case OPR:
        subtree_to_expr_opr(root, str, lvl);
        break;
    }
}

static void subtree_to_expr_opr(node_t* root, stream_t* str, expr_level_t lvl)
{
    expr_level_t new_lvl = get_lvl(root->key.opr);
    bool do_brcs = lvl > new_lvl;

    if (root->key.opr == MIN)
    {
        // if (do_brcs) str->buff.pushback('('); // NOTE: always false

        str->buff.pushback('-');
        subtree_to_expr(root->left, str, new_lvl);

        // if (do_brcs) str->buff.pushback(')');
        return;
    }

    for (size_t i = 0; i < sizeof(expr_funcs_list)/sizeof(*expr_funcs_list); i++)
    {
        if (expr_funcs_list[i].num == root->key.opr)
        {
            // if (do_brcs) str->buff.pushback('(');

            str->buff.pushrange(expr_funcs_list[i].name, strnlen(expr_funcs_list[i].name, MAXTOKLEN));
            str->buff.pushback('(');
            subtree_to_expr(root->left, str, new_lvl);
            str->buff.pushback(')');

            // if (do_brcs) str->buff.pushback(')');
            return;
        }
    }

    // infix binary oprs
    if (do_brcs) str->buff.pushback('(');

    subtree_to_expr(root->left, str, new_lvl);

    switch (root->key.opr)
    {
    case ADD:
        str->buff.pushback('+');
        break;

    case SUB:
        str->buff.pushback('-');
        break;

    case MUL:
        str->buff.pushback('*');
        break;

    case DIV:
        str->buff.pushback('/');
        break;

    case POW:
        str->buff.pushback('^');
        break;

    default:
        ERRMSG("opr = <wtf?>");
        return;
    }

    subtree_to_expr(root->right, str, new_lvl);

    if (do_brcs) str->buff.pushback(')');
}

static expr_level_t get_lvl(opr_num_t opr)
{
    switch (opr)
    {
    case ADD:
    case SUB:
        return E_LVL;

    case MUL:
    case DIV:
        return T_LVL;

    default:
        return P_LVL;
    }
}
