#ifndef LOADER_H
#define LOADER_H

#include "expr_nodes.h"

#define MAX_EXPR_LEN 100

const char* get_expr();
node_t* load(const char* expr);

#endif // LOADER_H
