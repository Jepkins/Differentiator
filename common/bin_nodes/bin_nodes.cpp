#include <stdio.h>
#include <cstdlib>
#include "bin_nodes.h"
#include "macro_helper.h"

node_t* new_node()
{
    return (node_t*) calloc(1, sizeof(node_t));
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

bool isleaf(node_t* node)
{
    if (!node)
        return false;

    return !(node->left || node->right);
}

node_relation_t get_relation(node_t* relative, node_t* anchor)
{
    if (!relative || !anchor)
        return NODE_BAD_CONNECT;

    if (relative->parent == anchor)
    {
        if (anchor->left == relative)
            return NODE_LEFT;

        if (anchor->right == relative)
            return NODE_RIGHT;

        return NODE_BAD_CONNECT;
    }
    if (anchor->parent == relative)
    {
        if (relative->left == anchor)
            return NODE_LEFT_PARENT;

        if (relative->right == anchor)
            return NODE_RIGHT_PARENT;

        return NODE_BAD_CONNECT;
    }
    return NODE_UNRELATED;
}

node_t* add_left_node(node_t* parent)
{
    if (!parent)
    {
        ERRMSG("Trying to add to nullptr!");
        return nullptr;
    }

    node_t* new_nd = new_node();
    if (!new_nd)
    {
        ERRMSG("Allocation error!");
        return nullptr;
    }

    new_nd->parent = parent;
    parent->left = new_nd;
    return new_nd;
}

node_t* add_right_node(node_t* parent)
{
    if (!parent)
    {
        ERRMSG("Trying to add to nullptr!");
        return nullptr;
    }

    node_t* new_nd = new_node();
    if (!new_nd)
    {
        ERRMSG("Allocation error!");
        return nullptr;
    }

    new_nd->parent = parent;
    parent->right = new_nd;
    return new_nd;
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
