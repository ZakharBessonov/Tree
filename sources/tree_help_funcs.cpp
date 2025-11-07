#include <stdio.h>
#include <stdlib.h>

#include "tree_structs.h"
#include "tree_general_funcs.h"
#include "tree_set_get.h"
#include "tree_consts.h"
#include "tree_dump.h"

extern FILE* logfileTree;

int OpenLogfileTree()
{
    logfileTree = fopen(LOG_FILE_NAME_TREE, "w");

    if (logfileTree == NULL)
    {
        printf("ERROR: An error occurred while opening logfileList.\n");
        return 1;
    }
    fprintf(logfileTree, "<link rel=\"stylesheet\" href=\"styles.css\">\n");
    fflush(logfileTree);

    return 0;
}

void CloseLogfileTree()
{
    fclose(logfileTree);
}

size_t TreeCheckNodes(TreeNode_t* node, size_t callCounter, const size_t elemCounter)
{
    if (node == NULL || callCounter > elemCounter)
    {
        return 0;
    }

    TreeNode_t* left = TreeGetLeft(node);
    TreeNode_t* right = TreeGetRight(node);

    return 1 + TreeCheckNodes(left, callCounter + 1, elemCounter) + TreeCheckNodes(right, callCounter + 1, elemCounter);
}

int TreeCompNodesByRanks(const void* pt1, const void* pt2)
{
    NodeAndRang node1 = *(const NodeAndRang*)pt1;
    NodeAndRang node2 = *(const NodeAndRang*)pt2;

    return node1.rang - node2.rang;
}
