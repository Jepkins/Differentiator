#include <stdlib.h>
#include "tailor.h"
#include "differ.h"

node_t* get_tailor(node_t* root, var_num_t var, double pnt, size_t degree)
{
    root = copy_tree(root);

    node_t* derv = root;

    context_t* cxt = new_context();
    *cxt->see(var) = pnt;
    size_t factorial = 1;

    root = new_node(VAL, calculate_expr(root, cxt));
    for (size_t i = 1; i <= degree; i++)
    {
        factorial *= i;
        derv = create_diff(derv, var);
        simplify_tree(derv);

        root =
            new_fork(OPR, ADD,
                root,
                new_fork(OPR, MUL,
                    new_node(VAL, calculate_expr(derv, cxt)),
                    new_fork(OPR, DIV,
                        new_fork(OPR, POW,
                            new_node(VAR, var),
                            new_node(VAL, (double) i)),
                        new_node(VAL, (double) factorial))));
    }
    simplify_tree(root);

    delete_context(cxt);

    return root;
}
