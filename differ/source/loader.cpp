#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "loader.h"
#include "communications.h"
#include "macro_helper.h"

const char* get_expr()
{
    char* buff = (char*) calloc(MAX_EXPR_LEN + 1, sizeof(char));

    printf("Enter expression...\n");
    size_t ret = fgets_no_lf(buff, MAX_EXPR_LEN, stdin);
    if (!ret)
    {
        ERRMSG("fgets did not read anything");
        free(buff);
        return nullptr;
    }
    if (strnlen(buff, MAX_EXPR_LEN) >= MAX_EXPR_LEN)
    {
        ERRMSG("Expression is too long!");
        free(buff);
        return nullptr;
    }

    return buff;
}

node_t* load(const char* expr)
{
    node_t* root = new_node();



    return root;
}
