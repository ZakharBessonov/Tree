#ifndef TREE_MACROS_HEADER
#define TREE_MACROS_HEADER

#define BEGIN do
#define END while(false)

#define PRINT_LOG_FILE_TREE(X, ...) BEGIN { fprintf(logfileTree, "<pre>\n%s:%d %s: <red>" X "</red>\n</pre>",__FILE__, __LINE__,\
                                   __func__, ##__VA_ARGS__);\
                                   fflush(logfileTree); } END

#define CALL_DUMP(X, Y) BEGIN { TreeDump(X, __FILE__, __func__, __LINE__, Y); } END

#endif
