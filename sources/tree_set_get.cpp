#include <stdio.h>
#include <stdlib.h>

#include "tree_structs.h"
#include "tree_set_get.h"
#include "tree_macros.h"

extern FILE* logfileTree;

// Getters

RetAndErrors TreeGetData(TreeNode_t* treeNode)
{
    if (treeNode == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: treeNode is NULL!\n");
        return {-1, NULL_TREE_NODE};
    }

    return {treeNode->data, TREE_OK};
}

TreeNode_t* TreeGetLeft(TreeNode_t* treeNode)
{
    if (treeNode == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: treeNode is NULL!\n");
        return NULL;
    }

    return treeNode->left;
}

TreeNode_t* TreeGetRight(TreeNode_t* treeNode)
{
    if (treeNode == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: treeNode is NULL!\n");
        return NULL;
    }

    return treeNode->right;
}

TreeNode_t* TreeGetRoot(Tree* tree)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return NULL;
    }

    return tree->root;
}

size_t TreeGetElemCounter(Tree* tree)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 0;
    }

    return tree->elemCounter;
}

size_t TreeGetCapacity(Tree* tree)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 0;
    }

    return tree->capacity;
}

int TreeGetFileCounter(Tree* tree)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return -1;
    }

    return tree->fileCounter;
}

NodeAndRang* TreeGetArrayOfPointers(Tree* tree)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return NULL;
    }

    return tree->arrayOfPointersToNodes;
}

TreeNode_t* TreeGetNode(Tree* tree, int index)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return NULL;
    }

    if (index >= (int)tree->capacity)
    {
        PRINT_LOG_FILE_TREE("ERROR: Index out of range!\n");
        return NULL;
    }

    return tree->arrayOfPointersToNodes[index].treeNode;
}

int TreeGetRangOfNode(Tree* tree, int index)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return -1;
    }

    if (index >= (int)tree->capacity)
    {
        PRINT_LOG_FILE_TREE("ERROR: Index out of range!\n");
        return -1;
    }

    return tree->arrayOfPointersToNodes[index].rang;
}

// Setters

int TreeSetData(TreeNode_t* treeNode, TreeElem_t value)
{
    if (treeNode == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: treeNode is NULL!\n");
        return 1;
    }

    treeNode->data = value;
    return 0;
}

int TreeSetLeft(TreeNode_t* treeNode, TreeNode_t* newLeft)
{
    if (treeNode == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: treeNode is NULL!\n");
        return 1;
    }

    treeNode->left = newLeft;
    return 0;
}

int TreeSetRight(TreeNode_t* treeNode, TreeNode_t* newRight)
{
    if (treeNode == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: treeNode is NULL!\n");
        return 1;
    }

    treeNode->right = newRight;
    return 0;
}

int TreeSetRoot(Tree* tree, TreeNode_t* newRoot)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 1;
    }

    tree->root = newRoot;
    return 0;
}

size_t TreeIncrementElemCounter(Tree* tree)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 1;
    }

    tree->elemCounter++;
    return 0;
}

size_t TreeDecrementElemCounter(Tree* tree)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 1;
    }

    if (tree->elemCounter == 0)
    {
        PRINT_LOG_FILE_TREE("ERROR: elemCounter is already 0!\n");
        return 1;
    }

    tree->elemCounter--;
    return 0;
}

int TreeIncrementFileCounter(Tree* tree)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 1;
    }

    tree->fileCounter++;
    return 0;
}

int TreeSetElemCounter(Tree* tree, size_t value)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 1;
    }

    tree->elemCounter = value;
    return 0;
}

int TreeSetCapacity(Tree* tree, size_t value)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 1;
    }

    tree->capacity = value;
    return 0;
}

int TreeSetArrayOfPointers(Tree* tree, NodeAndRang* arrayOfPt)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 1;
    }

    tree->arrayOfPointersToNodes = arrayOfPt;
    return 0;
}

int TreeSetNodeToArrayOfPt(Tree* tree, int index, TreeNode_t* node, int rang)
{
    if (tree == NULL)
    {
        PRINT_LOG_FILE_TREE("ERROR: tree is NULL!\n");
        return 1;
    }

    if (index >= (int)tree->capacity)
    {
        PRINT_LOG_FILE_TREE("ERROR: Index out of range!\n");
        return 1;
    }

    NodeAndRang nodeAndRang = {node, rang};

    tree->arrayOfPointersToNodes[index] = nodeAndRang;
    return 0;
}
