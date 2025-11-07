#ifndef TREE_GENERAL_FUNCS_HEADER
#define TREE_GENERAL_FUNCS_HEADER

#include "tree_structs.h"

int TreeCtor(Tree* tree, size_t capacity);

int TreeVerify(Tree* tree);

TreeNode_t* TreeInsertValue(Tree* tree, TreeElem_t value);

TreeNode_t* TreeNodeCtor(TreeNode_t* nodeForPaste, TreeElem_t value);

#endif
