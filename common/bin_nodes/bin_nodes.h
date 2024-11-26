#ifndef BIN_NODES_H
#define BIN_NODES_H

enum node_type_t {
    VAL,
    VAR,
    OPR
};

typedef union {
    double val;
    int    var;
    int    opr;
} node_key_t;

typedef struct node_t node_t;
struct node_t{
    node_type_t type;
    node_key_t key;
    node_t* left;
    node_t* right;
    node_t* parent;
};

enum node_relation_t {
    NODE_BAD_CONNECT = -1,
    NODE_UNRELATED = 0,
    NODE_LEFT,
    NODE_RIGHT,
    NODE_LEFT_PARENT,
    NODE_RIGHT_PARENT
};

node_t* new_node();
int delete_branch(node_t* root);
void free_node (node_t* node);

bool isleaf(node_t* node);
node_relation_t get_relation(node_t* relative, node_t* anchor);

node_t*  add_left_node(node_t* parent);
node_t* add_right_node(node_t* parent);

int preorder_route (node_t* root, void (*node_operation) (node_t*));
int inorder_route  (node_t* root, void (*node_operation) (node_t*));
int postorder_route(node_t* root, void (*node_operation) (node_t*));

#endif // BIN_NODES_H
