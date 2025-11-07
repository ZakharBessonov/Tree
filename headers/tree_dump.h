#ifndef TREE_DUMP_HEADER
#define TREE_DUMP_HEADER

void TreeDump(Tree* tree, const char* fileName, const char* func, int line, const char* message);

void TreePrintNode(TreeNode_t* node);

void ListCreateGraph(Tree* tree);

void TreePrintTitleOfGraphFile(FILE* graph);

void TreeWriteDescriptionOfNodes(Tree* tree, FILE* graph);

void TreeWriteDescriptionOfNodeForRoot(FILE* graph);

void TreeWriteDescriptionOfNode(Tree* tree, TreeNode_t* nodePt, FILE* graph);

void TreeWriteDescriptionOfRanks(Tree* tree, FILE* graph);

void TreeWriteDescriptionOfEdges(Tree* tree, FILE* graph);

#endif
