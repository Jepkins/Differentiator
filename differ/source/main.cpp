#include "tree_dumper.h"

int main()
{
    tree_dumper dmp;
    dmp.start("dumps");
    node_t nd = {};
    nd.type = VAL;
    nd.key.val = 4.343;
    dmp.new_dump(&nd);
    dmp.end();
    return 0;
}
