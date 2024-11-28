#include "tree_dumper.h"

int main()
{
    tree_dumper dmp;
    dmp.start("dumps");

    node_t* tree = new_fork(OPR, SUB, new_fork(OPR, MUL, new_node(VAL, 12), new_node(VAL, 11)), new_node(VAL, 32));
    dmp.new_dump(tree);

    delete_branch(tree);
    dmp.end();
    return 0;
}
