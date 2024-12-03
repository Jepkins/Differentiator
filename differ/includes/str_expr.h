#ifndef STR_EXPR_H
#define STR_EXPR_H

#include "expr_nodes.h"
#include "stream.h"

void sntxerr(stream_t* expr, const char* msg);
void get_W(stream_t* expr);

node_t* get_G(stream_t* expr);
node_t* get_E(stream_t* expr);
node_t* get_T(stream_t* expr);
node_t* get_P(stream_t* expr);
node_t* get_F(stream_t* expr);
node_t* get_V(stream_t* expr);
node_t* get_N(stream_t* expr);

stream_t* tree_to_expr(node_t* root);

#endif // STR_EXPR_H
