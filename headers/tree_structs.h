#ifndef TREE_STRUCTS_HEADER
#define TREE_STRUCTS_HEADER

typedef int TreeElem_t;

struct TreeNode_t
{
    TreeElem_t  data;
    TreeNode_t* left;
    TreeNode_t* right;
};

struct NodeAndRang
{
    TreeNode_t* treeNode;
    int         rang;
};

struct Tree
{
    TreeNode_t*  root;
    size_t       elemCounter;
    size_t       capacity;
    int          fileCounter;
    NodeAndRang* arrayOfPointersToNodes;
};

struct RetAndErrors
{
    TreeElem_t retValue;
    int        error;
};

enum Error
{
    TREE_OK = 0,
    NULL_TREE_POINTER = 1,
    NULL_TREE_NODE = 2,
    BAD_ELEM_COUNTER = 4,
    BAD_FILE_COUNTER = 8,
    NULL_ARRAY_OF_POINTERS = 16,
    BAD_NODES = 32,
};

#endif
