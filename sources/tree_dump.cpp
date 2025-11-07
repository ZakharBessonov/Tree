#include <stdio.h>
#include <stdlib.h>

#include "tree_structs.h"
#include "tree_general_funcs.h"
#include "tree_help_funcs.h"
#include "tree_set_get.h"
#include "tree_macros.h"
#include "tree_consts.h"
#include "tree_dump.h"

extern FILE* logfileTree;

void TreeDump(Tree* tree, const char* fileName, const char* func, int line, const char* message)
{
    int errors = TreeVerify(tree);
    fprintf(logfileTree, "<pre>\n"
                         "<h3> DUMP <red> from %s:</red> <blue>%s</blue> </h3>"
                         "Tree { %s:%d }", func, message, fileName, line);

    if (errors & NULL_TREE_POINTER)
    {
        fprintf(logfileTree, " (NULL_TREE_POINTER)\n"
                             "</pre>\n\n");
        return;
    }
    else
    {
        fprintf(logfileTree, "\n");
    }

    fprintf(logfileTree, "Capacity: %zu\n", TreeGetCapacity(tree));

    fprintf(logfileTree, "Counter of elements: ");
    if (errors & BAD_ELEM_COUNTER)
    {
        fprintf(logfileTree, " %zu (BAD_ELEM_COUNTER)\n", TreeGetElemCounter(tree));
    }
    else
    {
        fprintf(logfileTree, " %zu\n", TreeGetElemCounter(tree));
    }

    fprintf(logfileTree, "Elements in infix order: ");
    if (errors & BAD_NODES)
    {
        fprintf(logfileTree, "(BAD_NODES)");
    }
    else if (TreeGetRoot(tree) == NULL)
    {
        fprintf(logfileTree, "()");
    }
    else
    {
        TreePrintNode(TreeGetRoot(tree));
    }
    fprintf(logfileTree, "\n");

    fprintf(logfileTree, "Image: ");
    if (errors & NULL_ARRAY_OF_POINTERS)
    {
        fprintf(logfileTree, "(NULL_ARRAY_OF_POINTERS)\n");
    }
    else
    {
        ListCreateGraph(tree);
        fprintf(logfileTree, "\n<img src=graphs_png/graph%d.png width=100px>\n", TreeGetFileCounter(tree));
    }
    fprintf(logfileTree, "\n\n\n\n\n\n</pre>\n");
}

void TreePrintNode(TreeNode_t* node)
{
    fprintf(logfileTree, "(");

    if (TreeGetLeft(node) != NULL)
    {
        TreePrintNode(TreeGetLeft(node));
    }

    fprintf(logfileTree, "%d", TreeGetData(node).retValue);

    if (TreeGetRight(node) != NULL)
    {
        TreePrintNode(TreeGetRight(node));
    }

    fprintf(logfileTree, ")");
}

void ListCreateGraph(Tree* tree)
{
    TreeIncrementFileCounter(tree);
    int fileCounter = TreeGetFileCounter(tree);

    char graphFileName[GRAPH_FILE_NAME_MAX_LEN] = "";
    snprintf(graphFileName, GRAPH_FILE_NAME_MAX_LEN - 1, "graphs_texts/graph%d.txt", fileCounter);

    FILE* graph = fopen(graphFileName, "w");
    if (graph == NULL)
    {
        fprintf(logfileTree, "ERROR: An error was occurred while opening \"%s\".\n", graphFileName);
        return;
    }

    TreePrintTitleOfGraphFile(graph);

    TreeWriteDescriptionOfNodes(tree, graph);
    TreeWriteDescriptionOfEdges(tree, graph);

    fprintf(graph, "}\n");
    fclose(graph);

    char fmt[MAX_SIZE_OF_FORMAT_STRING] = "";
    snprintf(fmt, MAX_SIZE_OF_FORMAT_STRING -1, "dot graphs_texts/graph%d.txt -Tpng -o graphs_png/graph%d.png",
                                               fileCounter, fileCounter);
    system(fmt);
}

void TreePrintTitleOfGraphFile(FILE* graph)
{
    fprintf(graph, "digraph {\n");
    fprintf(graph, "nodesep = 0.5;\n");
    fprintf(graph, "rankdir=\"TB\";\n");
}

void TreeWriteDescriptionOfNodes(Tree* tree, FILE* graph)
{
    TreeWriteDescriptionOfNodeForRoot(graph);
    size_t elemCounter = TreeGetElemCounter(tree);

    for (int i = 0; i < (int)elemCounter; i++)
    {
        TreeWriteDescriptionOfNode(tree, TreeGetNode(tree, i), graph);
    }

    TreeWriteDescriptionOfRanks(tree, graph);
}

void TreeWriteDescriptionOfNodeForRoot(FILE* graph)
{
    fprintf(graph, "root [shape=rectangle, style=filled, fillcolor=\"%s\", label = \"ROOT\"];\n", GREEN);
}

void TreeWriteDescriptionOfNode(Tree* tree, TreeNode_t* nodePt, FILE* graph)
{
    TreeNode_t* left = TreeGetLeft(nodePt);
    TreeNode_t* right = TreeGetRight(nodePt);
    if (nodePt == TreeGetRoot(tree))
    {

        fprintf(graph, "node%p [shape=Mrecord, style=filled, fillcolor=\"%s\", label = \"{ %d | {<%p> %p | <%p> %p }}\";]\n",
                        nodePt, PURPLE, TreeGetData(nodePt).retValue, left, left, right, right);
        return;
    }

    fprintf(graph, "node%p [shape=Mrecord, style=filled, fillcolor=\"%s\", label = \"{ %d | {<%p> %p | <%p> %p }}\";]\n",
                    nodePt, BLUE, TreeGetData(nodePt).retValue, left, left, right, right);
}

void TreeWriteDescriptionOfRanks(Tree* tree, FILE* graph)
{
    NodeAndRang* arrayOfPointersToNodes = TreeGetArrayOfPointers(tree);
    fprintf(graph, "{rank = same; root}\n");
    size_t elemCounter = TreeGetElemCounter(tree);

    qsort(arrayOfPointersToNodes, elemCounter, sizeof(NodeAndRang), TreeCompNodesByRanks);

    if (elemCounter != 0)
    {
        fprintf(graph, "{rank = same; node%p ", arrayOfPointersToNodes[0].treeNode);
        for (int i = 1; i < (int)elemCounter; i++)
        {
            if (arrayOfPointersToNodes[i].rang != arrayOfPointersToNodes[i - 1].rang)
            {
                fprintf(graph, "}\n"
                               "{rank = same ");
            }
            fprintf(graph, "; node%p", arrayOfPointersToNodes[i].treeNode);
        }
        fprintf(graph, "}\n");
    }
}

void TreeWriteDescriptionOfEdges(Tree* tree, FILE* graph)
{
    fprintf(graph, "edge[weight=0, arrowsize=0.8];\n");
    NodeAndRang* arrayOfPointersToNodes = TreeGetArrayOfPointers(tree);
    size_t elemCounter = TreeGetElemCounter(tree);

    if (elemCounter == 0)
    {
        return;
    }

    TreeNode_t* nowNode = NULL;
    TreeNode_t* left = NULL;
    TreeNode_t* right = NULL;

    fprintf(graph, "root -> node%p;\n", arrayOfPointersToNodes[0].treeNode);
    for (int i = 0; i < (int)elemCounter; i++)
    {
        nowNode = arrayOfPointersToNodes[i].treeNode;
        left = TreeGetLeft(nowNode);
        right = TreeGetRight(nowNode);

        if (left != NULL)
        {
            fprintf(graph, "node%p : <%p> -> node%p;\n", nowNode, left, left);
        }

        if (right != NULL)
        {
            fprintf(graph, "node%p : <%p> -> node%p;\n", nowNode, right, right);
        }
    }
}
