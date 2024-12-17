#include "math.h"
#include "loader.h"
#include "str_expr.h"
#include "differ.h"
#include "tree_dumper.h"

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
