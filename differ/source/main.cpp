#include "loader.h"
#include "tree_dumper.h"

int main()
{
    tree_dumper dmp;
    dmp.start("dumps");

    node_t* tree = load();
    dmp.new_dump(tree);

    delete_branch(tree);
    dmp.end();
    return 0;
}
