#ifndef EXPR_NODES_H
#define EXPR_NODES_H

#include "myvec.h"

enum node_type_t {
    VAL,
    VAR,
    OPR
};

//============================
typedef double value_t;
//============================
enum var_num_t {
    VX,
    VY,
    VA
};

typedef struct {
    var_num_t num;
    const char* name;
} var_t;

static const var_t expr_vars_list[] =
   {{VX, "x"},
    {VY, "y"},
    {VA, "a"}};
//=============================
enum opr_num_t {
    ADD,
    SUB,
    MUL,
    DIV,
    POW,
    MIN,
    SQRT,
    LOG,
    SIN,
    COS,
    TAN,
    COT
};

typedef struct {
    opr_num_t num;
    const char* name;
} opr_t;

static const opr_t expr_funcs_list[] =
   {{SQRT, "sqrt"},
    {LOG,  "log"},
    {SIN,  "sin"},
    {COS,  "cos"},
    {TAN,  "tan"},
    {COT,  "cot"}};
//=============================

typedef myvec_t <double> context_t;

context_t* new_context();
void       delete_context(context_t* cxt);

typedef union {
    value_t   val;
    var_num_t var;
    opr_num_t opr;
} node_key_t;

typedef struct node_t node_t;
struct node_t {
    node_type_t type;
    node_key_t key;
    node_t* left;
    node_t* right;
};

node_t* new_node(node_type_t type = VAL, double value = 0);
node_t* new_fork(node_type_t type, double value, node_t* left = nullptr, node_t* right = nullptr);
node_t* add_left_node (node_t* parent, node_type_t type = VAL, double value = 0);
node_t* add_right_node(node_t* parent, node_type_t type = VAL, double value = 0);

int delete_branch(node_t* root);
void free_node (node_t* node);

node_t* copy_tree(node_t* root);
// MIND: UB if dst and asnt are vertically related
bool move_tree(node_t* dst, node_t* asnt);
bool swap_tree(node_t* tr1, node_t* tr2);
// MIND: UB if parent is not ancestor of child
bool move_child(node_t* parent, node_t* child);


bool isleaf(node_t* node);
bool isparent(node_t* potential_parent, node_t* potential_child);

void simplify_tree(node_t* root);

double skip_vars(var_num_t num);

double calculate_expr(node_t* expr, context_t* context);

const char* var_num_to_name(var_num_t num);
const char* opr_num_to_name(opr_num_t num);

int preorder_route (node_t* root, void (*node_operation) (node_t*));
int inorder_route  (node_t* root, void (*node_operation) (node_t*));
int postorder_route(node_t* root, void (*node_operation) (node_t*));

#endif // EXPR_NODES_H
