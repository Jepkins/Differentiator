#include <stdio.h>
#include <cstdlib>
#include <cstring>
#include "expr_nodes.h"
#include "macro_helper.h"
node_t* new_node(node_type_t type, double value)
{
    node_t* nd = (node_t*) calloc(1, sizeof(node_t));
    if (!nd)
    {
        ERRMSG("Allocation error!");
        return nullptr;
    }

    nd->type = type;
    switch (type)
    {
    case VAL:
        nd->key.val = value;
        break;

    case VAR:
        nd->key.var = (var_num_t) value;
        break;

    case OPR:
        nd->key.opr = (opr_num_t) value;
        break;
    }

    return nd;
}

node_t* new_fork(node_type_t type, double value, node_t* left, node_t* right)
{
    node_t* fork = new_node(type, value);
    if (!fork) return nullptr;

    fork->left  = left;
    fork->right = right;

    return fork;
}

node_t* add_left_node(node_t* parent, node_type_t type, double value)
{
    if (!parent)
    {
        ERRMSG("Trying to add to nullptr!");
        return nullptr;
    }

    node_t* new_nd = new_node(type, value);
    if (!new_nd)
    {
        ERRMSG("Allocation error!");
        return nullptr;
    }

    parent->left = new_nd;
    return new_nd;
}

node_t* add_right_node(node_t* parent, node_type_t type, double value)
{
    if (!parent)
    {
        ERRMSG("Trying to add to nullptr!");
        return nullptr;
    }

    node_t* new_nd = new_node(type, value);
    if (!new_nd)
    {
        ERRMSG("Allocation error!");
        return nullptr;
    }

    parent->right = new_nd;
    return new_nd;
}

void free_node (node_t* node)
{
    if (!node)
        return;

    free(node);
}

int delete_branch(node_t* root)
{
    return postorder_route(root, free_node);
}

node_t* copy_tree(node_t* root)
{
    if (!root)
        return nullptr;

    node_t* new_root = new_node();

    memcpy(new_root, root, sizeof(*root));

    new_root->left  = copy_tree(root->left);
    new_root->right = copy_tree(root->right);

    return new_root;
}

bool isleaf(node_t* node)
{
    if (!node)
        return false;

    return !(node->left || node->right);
}

int preorder_route (node_t* root, void (*node_operation) (node_t*))
{
    if (!root)
        return 0;

    int ret = 1;
    node_operation(root);
    ret += preorder_route(root->left,  node_operation);
    ret += preorder_route(root->right, node_operation);
    return ret;
}

int inorder_route (node_t* root, void (*node_operation) (node_t*))
{
    if (!root)
        return 0;

    int ret = 1;
    ret += inorder_route(root->left,  node_operation);
    node_operation(root);
    ret += inorder_route(root->right, node_operation);
    return ret;
}

int postorder_route (node_t* root, void (*node_operation) (node_t*))
{
    if (!root)
        return 0;

    int ret = 1;
    ret += postorder_route(root->left,  node_operation);
    ret += postorder_route(root->right, node_operation);
    node_operation(root);
    return ret;
}
