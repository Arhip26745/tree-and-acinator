#include "tree_header.h"

//-------------------------------------------------------------------------------------//

tree_node_t* NewTreeNode(const char* elem)
{
    PRINTF_DBG("#--------start NewTreeNode--------#\n");

    assert(elem != NULL);

    tree_node_t* new_tree_node =(tree_node_t*) calloc(1, sizeof(tree_node_t));
    assert(new_tree_node != NULL);

    size_t length = strlen(elem);

    new_tree_node->elem_tree = (char*) calloc(1,length + 1);

    if(new_tree_node->elem_tree == NULL)
    {
        free(new_tree_node);
        return NULL;
    }

    strcpy(new_tree_node->elem_tree, elem);

    new_tree_node->left = NULL;
    new_tree_node->right = NULL;
    new_tree_node->parent = NULL;
    new_tree_node->distance_to_the_root = 0;

    PRINTF_DBG("#--------end NewTreeNode--------#\n");

    return new_tree_node;
}

tree_node_t* DeleteTreeNode(tree_node_t* tree_node)
{
    if(tree_node == NULL)
        return NULL;

    PRINTF_DBG("#--------start DeleteTreeNode--------#\n");

    if(tree_node->parent != NULL)
    {
        if(tree_node->parent->left == tree_node)
            tree_node->parent->left = NULL;

        if(tree_node->parent->right == tree_node)
            tree_node->parent->right = NULL;
    }

    DeleteTreeNode(tree_node->left);
    DeleteTreeNode(tree_node->right);

    free(tree_node->elem_tree);
    free(tree_node);

    PRINTF_DBG("#--------end DeleteTreeNode--------#\n");

    return NULL;
}

void LinkRight(tree_node_t* old_tree_node_t, tree_node_t* new_tree_node_t)
{
    PRINTF_DBG("#--------start LinkRight--------#\n");

    assert(old_tree_node_t != NULL);
    assert(new_tree_node_t != NULL);

    old_tree_node_t->right = new_tree_node_t;
    new_tree_node_t->parent = old_tree_node_t;

    new_tree_node_t->distance_to_the_root = old_tree_node_t->distance_to_the_root + 1;

    PRINTF_DBG("#--------end LinkRight--------#\n");
}

void LinkLeft(tree_node_t* old_tree_node_t, tree_node_t* new_tree_node_t)
{
    PRINTF_DBG("#--------start LinkRight--------#\n");

    assert(old_tree_node_t != NULL);
    assert(new_tree_node_t != NULL);

    old_tree_node_t->left = new_tree_node_t;
    new_tree_node_t->parent = old_tree_node_t;

    new_tree_node_t->distance_to_the_root = old_tree_node_t->distance_to_the_root + 1;
    
    PRINTF_DBG("#--------end LinkRight--------#\n");
}
