#include "math.h"
#include "loader.h"
#include "str_expr.h"
#include "differ.h"
#include "tree_dumper.h"

static double var_teller (var_num_t num);

int main()
{
    tree_dumper dmp;
    dmp.start("dumps");

    node_t* tree = load();

    if (tree)
    {
        dmp.new_dump(tree, "init");

        simplify_tree(tree);
        dmp.new_dump(tree, "simplified");

        printf("f(x = 1) = %lg\n", calculate_expr(tree, var_teller));

        node_t* dtree = create_diff(tree, VX);
        dmp.new_dump(dtree, "derivated");

        simplify_tree(dtree);
        dmp.new_dump(dtree, "simplified");

        stream_t* dstr = tree_to_expr(dtree);
        printf("diff: %s\n", dstr->buff.see(0));
        stream_delete(dstr);

        delete_branch(dtree);
    }

    delete_branch(tree);
    dmp.end();
    return 0;
}


static double var_teller (var_num_t num)
{
    switch (num)
    {
    case VX:
        return 1;

    default:
        return NAN;
    }
}
