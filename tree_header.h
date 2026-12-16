#ifndef TREE_HEADER_H
#define TREE_HEADER_H

#include <algorithm>
#include <assert.h>
#include <csetjmp>
#include <cstddef>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <sys/stat.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <errno.h>
#include <stdint.h>
#include <limits.h>
#include <ctype.h>

//--------------------------------------------------------------------------------------//
// typedef int tree_elem;
typedef char* tree_elem;

#define ON_CANARY
#define ON_DEBUG
// #define TREE_ELEM_FORMAT "%d"
#define TREE_ELEM_FORMAT "%s"
#define TREE_ELEM_SCAN_FORMAT "%1023[^\"]"
#define FPRINTF_INFORM(file) fprintf(file, "%s %s %s %d    ", __DATE__, __TIME__, __FILE__, __LINE__)
#define PRINTF_INFORM() printf("%s %s %s %d    ", __DATE__, __TIME__, __FILE__, __LINE__)

#ifdef ON_DEBUG
    #define PRINTF_DBG(...) ((void)printf(__VA_ARGS__))
#else
    #define PRINTF_DBG(...) ((void)0)
#endif
                                                                                                    
// #define VERIFY(RETURN_MACRO)                                                            \
//     if (RETURN_MACRO != STACK_OK)                                                       \
//         {                                                                               \
//             TreeDump(stk);                                                             \
//             return RETURN_MACRO;                                                        \
//         }  

//-------------------------------------------------------------------------------------//

// const int MAJICK = 1024;

enum Change
{
    MAX_SIZE                    = 1024,
    LEN_FILE                    = 100,
    POISON                      = 0x901304,
    MAX_DEPTH                   = 512

};

struct tree_node_t  
{
    tree_elem elem_tree;
    tree_node_t* left = NULL;
    tree_node_t* right = NULL;
    tree_node_t* parent = NULL;
    size_t distance_to_the_root = POISON;

    // TODO ON_DEBUG (...) for files 
};

typedef struct file
{
    char png_filename [LEN_FILE] = {0};
    char dot_filename [LEN_FILE] = {0};
    char time_filename [LEN_FILE] = {0};
    char txt_filename [LEN_FILE] = {0};

} FL;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

size_t StreamFile(const char* name_file);
int OpenReadFile(const char* name_file);
int OpenWriteFile(const char* name_file);
char* ReadFile(size_t len, int fn);

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

tree_node_t* NewTreeNode(const char* elem);
tree_node_t* DeleteTreeNode(tree_node_t* tree_node);
void LinkRight(tree_node_t* old_tree_node, tree_node_t* new_tree_node);
void LinkLeft(tree_node_t* old_tree_node, tree_node_t* new_tree_node);

//---------------------------------------------------------------------------------------------------------------//

void TreePrintfPreorder(const tree_node_t* tree_node, FILE* file);
void TreePrintfInorder(const tree_node_t* tree_node, FILE* file);
void TreePrintfPostorder(const tree_node_t* tree_node, FILE* file);

//---------------------------------------------------------------------------------------------------------------//

tree_node_t* TreeParsPreorder(char** preorder_data_pointer);
tree_node_t* TreeParsInorder(char** preorder_data_pointer);
tree_node_t* TreeParsPostorder(char** preorder_data_pointer);

//---------------------------------------------------------------------------------------------------------------//

void TreeMakeFailAndRecords(FL* file);
size_t TreeDepth(const tree_node_t* tree_node, size_t tree_depth);
void TreeDumpTreeNodeDot(const tree_node_t* tree_node, const tree_node_t* tree_node_now, FILE* file_dot);
void TreeDumpDotAndPng(const tree_node_t* tree_node, const tree_node_t* tree_node_now, const FL* file_time);
void TreeMakeHTML(const tree_node_t* tree_node, const tree_node_t* tree_node_now, const FL* file_time, FILE* html_file);
void TreeMakePngDump(const char* dot_file, const char* png_file);
void TreeAuxiliary(FILE* dot_fp, size_t tree_depth);

//---------------------------------------------------------------------------------------------------------------//

tree_node_t* AkinatorConstructTree(tree_node_t* tree_node, tree_node_t* tree_node_now, const FL* file);
tree_node_t* CreateNewAnswerAkinator(tree_node_t* tree_node_now);



#endif