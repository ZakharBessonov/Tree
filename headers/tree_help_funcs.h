#ifndef TREE_HELP_FUNCS_HEADER
#define TREE_HELP_FUNCS_HEADER

#include "tree_structs.h"

int OpenLogfileTree();

void CloseLogfileTree();

size_t TreeCheckNodes(TreeNode_t* node, size_t callCounter, const size_t elemCounter);

int TreeCompNodesByRanks(const void* pt1, const void* pt2);

#endif
