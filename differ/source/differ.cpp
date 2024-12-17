#include <math.h>
#include "differ.h"
#include "macro_helper.h"

static node_t* create_diff_opr(node_t* root, var_num_t var_num);

#define cRoot copy_tree(root)
#define dL create_diff(root->left, var_num)
#define dR create_diff(root->right, var_num)
#define cL copy_tree(root->left)
#define cR copy_tree(root->right)
#define nF(type, key, ...) new_fork(type, key, __VA_ARGS__)

#define IS1(node) (node->type == VAL && node->key.val == 1)
#define IS0(node) (node->type == VAL && node->key.val == 0)

node_t* create_diff(node_t* root, var_num_t var_num)
{
    if (!root)
        return nullptr;

    switch (root->type)
    {
    case VAL:
        return new_node(VAL, 0);

    case VAR:
        if (root->key.var == var_num)
            return new_node(VAL, 1);

        else
            return new_node(VAL, 0);

    case OPR:
        return create_diff_opr(root, var_num);
    }

    return nullptr;
}

static node_t* create_diff_opr(node_t* root, var_num_t var_num)
{
    double temp = 0;

    switch (root->key.opr)
    {
    case ADD:
    case SUB:
        return nF(OPR, root->key.opr, dL, dR);

    case MUL:
        return nF(OPR, ADD, nF(OPR, MUL, dL, cR), nF(OPR, MUL, cL, dR));

    case DIV:
        if (IS0(root->right))
        {
            ERRMSG("Dividing by zero detected!");
            return nullptr;
        }
        return
            nF(OPR, DIV,
                nF(OPR, SUB,
                    nF(OPR, MUL, dL, cR),
                    nF(OPR, MUL, cL, dR)),
                nF(OPR, POW, cR, new_node(VAL, 2)));

    case POW:
        temp = calculate_expr(root->right, skip_vars);
        if (!isnan(temp))
        {
            return
                nF(OPR, MUL,
                    nF(OPR, MUL, new_node(VAL, temp), dL),
                    nF(OPR, POW, cL, new_node(VAL, temp - 1)));
        }

        temp = calculate_expr(root->left, skip_vars);
        if (!isnan(temp))
        {
            return
                nF(OPR, MUL,
                    nF(OPR, LOG, new_node(VAL, temp)),
                    nF(OPR, MUL, dR, cRoot));
        }

        return
            nF(OPR, MUL,
                cRoot,
                nF(OPR, ADD,
                    nF(OPR, MUL, dL, nF(OPR, LOG, cR)),
                    nF(OPR, DIV, nF(OPR, MUL, cL, dR), cR)));

    case MIN:
        return nF(OPR, MIN, dL);

    case SQRT:
        return nF(OPR, DIV, dL, nF(OPR, MUL, new_node(VAL, 2), cRoot));

    case LOG:
        return nF(OPR, DIV, dL, cL);

    case SIN:
        return nF(OPR, MUL, dL, nF(OPR, COS, cL));

    case COS:
        return
            nF(OPR, MUL,
                dL,
                nF(OPR, MIN, nF(OPR, SIN, cL)));

    case TAN:
        return
            nF(OPR, DIV,
                dL,
                nF(OPR, POW, nF(OPR, COS, cL), new_node(VAL, 2)));

    case COT:
        return
            nF(OPR, MIN,
                nF(OPR, DIV,
                    dL,
                    nF(OPR, POW, nF(OPR, SIN, cL), new_node(VAL, 2))));
    }

    return nullptr;
}
