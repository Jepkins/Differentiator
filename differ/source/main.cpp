#include "math.h"
#include "loader.h"
#include "str_expr.h"
#include "differ.h"
#include "tailor.h"
#include "tree_dumper.h"

int main()
{
    tree_dumper dmp;
    dmp.start("dumps");

    node_t* tree = load();

    if (tree)
    {
        simplify_tree(tree);

        dmp.new_dump(tree, "simplified");

        stream_t* str = tree_to_expr(tree);
        printf("simplified: %s\n", str->buff.see(0));
        stream_delete(str);
    //===================================================
        node_t* dtree = create_diff(tree, VX); /* TEMP */ printf("got derv\n");
        dmp.new_dump(dtree, "derivated");

        simplify_tree(dtree);


        stream_t* dstr = tree_to_expr(dtree);
        printf("diff: %s\n", dstr->buff.see(0));
        stream_delete(dstr);

        delete_branch(dtree);
    //===================================================
        node_t* tailor = get_tailor(tree, VX, 0, 6);

        dmp.new_dump(tailor, "tailor");

        stream_t* tstr = tree_to_expr(tailor);
        printf("tailor: %s\n", tstr->buff.see(0));
        stream_delete(tstr);

        delete_branch(tailor);
    }

    delete_branch(tree);
    dmp.end();
    return 0;
}
