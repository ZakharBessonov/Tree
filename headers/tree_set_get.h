#ifndef TREE_SET_GET_HEADER
#define TREE_SET_GET_HEADER

#include "tree_structs.h"

// Getters

RetAndErrors TreeGetData(TreeNode_t* treeNode);

TreeNode_t* TreeGetLeft(TreeNode_t* treeNode);

TreeNode_t* TreeGetRight(TreeNode_t* treeNode);

TreeNode_t* TreeGetRoot(Tree* tree);

size_t TreeGetElemCounter(Tree* tree);

size_t TreeGetCapacity(Tree* tree);

int TreeGetFileCounter(Tree* tree);

NodeAndRang* TreeGetArrayOfPointers(Tree* tree);

TreeNode_t* TreeGetNode(Tree* tree, int index);

int TreeGetRangOfNode(Tree* tree, int index);

// Setters

int TreeSetData(TreeNode_t* treeNode, TreeElem_t value);

int TreeSetLeft(TreeNode_t* treeNode, TreeNode_t* newLeft);

int TreeSetRight(TreeNode_t* treeNode, TreeNode_t* newRight);

int TreeSetRoot(Tree* tree, TreeNode_t* newRoot);

size_t TreeIncrementElemCounter(Tree* tree);

size_t TreeDecrementElemCounter(Tree* tree);

int TreeIncrementFileCounter(Tree* tree);

int TreeSetElemCounter(Tree* tree, size_t value);

int TreeSetCapacity(Tree* tree, size_t value);

int TreeSetArrayOfPointers(Tree* tree, NodeAndRang* arrayOfPt);

int TreeSetNodeToArrayOfPt(Tree* tree, int index, TreeNode_t* node, int rang);

#endif
