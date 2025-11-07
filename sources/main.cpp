#include <stdio.h>
#include <stdlib.h>

#include "tree_structs.h"
#include "tree_general_funcs.h"
#include "tree_help_funcs.h"
#include "tree_dump.h"
#include "tree_macros.h"

FILE* logfileTree = NULL;

int main()
{
    atexit(CloseLogfileTree);

    if (OpenLogfileTree())
    {
        return 0;
    }

    Tree tree = {};
    TreeCtor(&tree, 11);
    CALL_DUMP(&tree, "Before changes");
    TreeInsertValue(&tree, 3);
    TreeInsertValue(&tree, 12);
    TreeInsertValue(&tree, 1);
    TreeInsertValue(&tree, 0);
    TreeInsertValue(&tree, 45);
    TreeInsertValue(&tree, 32);
    TreeInsertValue(&tree, 15);
    TreeInsertValue(&tree, 7);
    TreeInsertValue(&tree, 11);
    //TreeInsertValue(&tree, 44);
    //TreeInsertValue(&tree, 3);

    //TreeDelete();

    return 0;
}
