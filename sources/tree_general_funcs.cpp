#include <stdio.h>
#include <stdlib.h>

#include "tree_structs.h"
#include "tree_general_funcs.h"
#include "tree_help_funcs.h"
#include "tree_set_get.h"
#include "tree_macros.h"
#include "tree_dump.h"
#include "tree_consts.h"

extern FILE* logfileTree;

int TreeCtor(Tree* tree, size_t capacity)
{
    TreeSetCapacity(tree, capacity);
    NodeAndRang* tempPt = (NodeAndRang*)calloc(capacity, sizeof(NodeAndRang));
    TreeSetElemCounter(tree, 0);

    if (tempPt == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: An error was occurred while creating arrayOfPointersToNodes!\n");
        return 1;
    }

    TreeSetArrayOfPointers(tree, tempPt);
    return 0;
}

int TreeVerify(Tree* tree)
{
    int errors = TREE_OK;

    if (tree == NULL)
    {
        return NULL_TREE_POINTER;
    }

    size_t elemCounter = TreeGetElemCounter(tree);
    size_t capacity = TreeGetCapacity(tree);

    if (elemCounter > capacity)
    {
        errors |= BAD_ELEM_COUNTER;
    }

    int fileCounter = TreeGetFileCounter(tree);
    if (fileCounter < 0)
    {
        errors |= BAD_FILE_COUNTER;
    }

    NodeAndRang* arrayOfPointersToNodes = TreeGetArrayOfPointers(tree);
    if (arrayOfPointersToNodes == NULL)
    {
        errors |= NULL_ARRAY_OF_POINTERS;
    }

    TreeNode_t* root = tree->root;
    if (TreeCheckNodes(root, 0, elemCounter) != elemCounter)
    {
        errors |= BAD_NODES;
    }

    return errors;
}

TreeNode_t* TreeInsertValue(Tree* tree, TreeElem_t value)
{
    int errors = TreeVerify(tree);
    if (errors)
    {
        PRINT_LOG_FILE_TREE("ERROR: Damaged tree was passed. Action canceled.\n");
        CALL_DUMP(tree, "Error!");
        return NULL;
    }

    TreeNode_t* nodeForPaste = TreeGetRoot(tree);
    TreeNode_t* nextNode = TreeGetRoot(tree);
    int rang = 1;

    //
    printf("%p %p\n", nextNode, nodeForPaste);
    //
    while (nextNode != NULL)
    {
        nodeForPaste = nextNode;

        if (TreeGetData(nextNode).retValue >= value)
        {
            nextNode = TreeGetLeft(nextNode);
        }
        else
        {
            nextNode = TreeGetRight(nextNode);
        }
        rang++;
    }

    TreeNode_t* tempPt = TreeNodeCtor(nodeForPaste, value);

    if (tempPt == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: An error occurred while allocating memory for node.\n");
        return NULL;
    }

    if (nodeForPaste == NULL)       // if there are no nodes in tree
    {
        TreeSetRoot(tree, tempPt);
    }

    TreeSetNodeToArrayOfPt(tree, (int)TreeGetElemCounter(tree), tempPt, rang);
    printf("%d\n", rang);
    TreeIncrementElemCounter(tree);

#ifdef DEBUGMODE
    char message[MAX_SIZE_OF_MESSAGE] = "";
    snprintf(message, MAX_SIZE_OF_MESSAGE - 1, "After insert(%d)", value);
    CALL_DUMP(tree, message);
#endif

    return tempPt;
}

TreeNode_t* TreeNodeCtor(TreeNode_t* nodeForPaste, TreeElem_t value)
{
    TreeNode_t* newNode = (TreeNode_t*)calloc(1, sizeof(TreeNode_t));
    if (newNode == NULL)
    {
        return NULL;
    }

    TreeSetData(newNode, value);

    if (nodeForPaste != NULL)
    {
        if (TreeGetData(nodeForPaste).retValue >= value)
        {
            TreeSetLeft(nodeForPaste, newNode);
        }
        else
        {
            TreeSetRight(nodeForPaste, newNode);
        }
    }

    return newNode;
}


