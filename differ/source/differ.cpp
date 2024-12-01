#include "differ.h"

static node_t* create_diff_opr(node_t* root, var_num_t var_num);

#define dL create_diff(root->left, var_num)
#define dR create_diff(root->right, var_num)
#define cL copy_tree(root->left)
#define cR copy_tree(root->right)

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
            return copy_tree(root);

    case OPR:
        return create_diff_opr(root, var_num);
    }

    return nullptr;
}

static node_t* create_diff_opr(node_t* root, var_num_t var_num)
{
    switch (root->key.opr)
    {
    case ADD:
    case SUB:
        return new_fork(OPR, root->key.opr, dL, dR);

    case MUL:
        return new_fork(OPR, ADD, new_fork(OPR, MUL, dL, cR), new_fork(OPR, MUL, cL, dR));

    case DIV:
        return new_fork(OPR, DIV, new_fork(OPR, SUB, new_fork(OPR, MUL, dL, cR), new_fork(OPR, MUL, cL, dR)), new_fork(OPR, MUL, cR, cR));
    }

    return nullptr;
}
