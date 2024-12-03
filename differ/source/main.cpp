#include "loader.h"
#include "str_expr.h"
#include "differ.h"
#include "tree_dumper.h"

int main()
{
    tree_dumper dmp;
    dmp.start("dumps");

    node_t* tree = load();
    node_t* dtree = create_diff(tree, VX);

    if (tree && dtree)
    {
        dmp.new_dump(tree, "init");

        dmp.new_dump(dtree, "derivated");

        simplify_tree(dtree);
        dmp.new_dump(dtree, "simplified");
    }

    stream_t* str = tree_to_expr(dtree);

    printf("diff: %s\n", str->buff.see(0));

    stream_delete(str);
    delete_branch(tree);
    delete_branch(dtree);
    dmp.end();
    return 0;
}
