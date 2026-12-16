#include "tree_header.h"


bool ReadSymbol(char** data_pointer, char expected)
{
    assert(data_pointer != NULL);
    assert(*data_pointer != NULL);

    char* data = *data_pointer;

    if(*data != expected)
    {
        PRINTF_INFORM();
        printf("ERROR\n");
        return false;
    }

    data++;

    *data_pointer = data;

    return true;
}

void ReadText(char** data_pointer, char* text)
{
    assert(data_pointer != NULL);
    assert(*data_pointer != NULL);
    assert(text != NULL);

    if(ReadSymbol(data_pointer, '"') == false)
        return;

    char* data = *data_pointer;

    size_t position = 0;
    size_t length = 0;

    while(data[position] != '"')
    {
        if(data[position] == '\0')
        {
            PRINTF_INFORM();
            printf("ERROR\n");
            return;
        }

        char symbol = data[position];

        position++;

        if(length >= MAX_SIZE - 1)
        {
            PRINTF_INFORM();
            printf("ERROR\n");
            return;
        }

        text[length] = symbol;

        length++;
    }

    text[length] = '\0';

    position++;

    *data_pointer = data + position;

    return;
}

bool ReadStart(char** data_pointer, size_t depth, bool* empty)
{
    assert(data_pointer != NULL);
    assert(*data_pointer != NULL);
    assert(empty != NULL);

    *empty = false;

    if(depth > MAX_DEPTH)
    {
        PRINTF_INFORM();
        printf("ERROR\n");
        return false;
    }

    if(ReadSymbol(data_pointer, '(') == false)
        {
            PRINTF_INFORM();
            printf("ERROR\n");
            return false;
        }

    char* data = *data_pointer;

    if(*data == ')')
    {
        *empty = true;

        data++;

        *data_pointer = data;
    }

    return true;
}

tree_node_t* FinishNode(char** data_pointer, const char* text, tree_node_t* left, tree_node_t* right, size_t depth)
{
    assert(data_pointer != NULL);
    assert(*data_pointer != NULL);

    if(errno == 0 && ReadSymbol(data_pointer, ')'))
    {
        tree_node_t* tree_node = NewTreeNode(text);

        if(tree_node != NULL)
        {
            tree_node->left = left;
            tree_node->right = right;
            tree_node->distance_to_the_root = depth;

            if(left != NULL)
                left->parent = tree_node;

            if(right != NULL)
                right->parent = tree_node;

            errno = 0;

            return tree_node;
        }

        if(errno == 0)
            {
                PRINTF_INFORM();
                printf("ERROR\n");
                return NULL;
            }
    }

    int saved_error = errno;

    DeleteTreeNode(left);
    DeleteTreeNode(right);

    errno = saved_error;

    return NULL;
}

tree_node_t* ReadPreorder(char** data_pointer, size_t depth)
{
    assert(data_pointer != NULL);
    assert(*data_pointer != NULL);

    bool empty = false;

    if(ReadStart(data_pointer, depth, &empty) == false)
        {
            PRINTF_INFORM();
            printf("ERROR\n");
            return NULL;
        }

    if(empty)
        {
            return NULL;
        }

    char text[MAX_SIZE] = {0};

    ReadText(data_pointer, text);

    if(errno != 0)
        {
            PRINTF_INFORM();
            printf("ERROR\n");
            return NULL;
        }

    tree_node_t* left = ReadPreorder(data_pointer, depth + 1);
    tree_node_t* right = NULL;

    if(errno == 0)
        right = ReadPreorder(data_pointer, depth + 1);

    return FinishNode(data_pointer, text, left, right, depth);
}

tree_node_t* ReadInorder(char** data_pointer,size_t depth)
{
    assert(data_pointer != NULL);
    assert(*data_pointer != NULL);

    bool empty = false;

    if(ReadStart(data_pointer, depth, &empty) == false)
        {
            PRINTF_INFORM();
            printf("ERROR\n");
            return NULL;
        }

    if(empty)
        {
            return NULL;
        }

    char text[MAX_SIZE] = {0};

    tree_node_t* left = ReadInorder(data_pointer, depth + 1);
    tree_node_t* right = NULL;

    if(errno == 0)
        ReadText(data_pointer, text);

    if(errno == 0)
        right = ReadInorder(data_pointer, depth + 1);

    return FinishNode(data_pointer, text, left, right, depth);
}

tree_node_t* ReadPostorder(char** data_pointer, size_t depth)
{
    assert(data_pointer != NULL);
    assert(*data_pointer != NULL);

    bool empty = false;

    if(ReadStart(data_pointer, depth, &empty) == false)
        {
            PRINTF_INFORM();
            printf("ERROR\n");
            return NULL;
        }

    if(empty)
        {
            return NULL;
        }

    char text[MAX_SIZE] = {0};

    tree_node_t* left = ReadPostorder(data_pointer, depth + 1);
    tree_node_t* right = NULL;

    if(errno == 0)
        right = ReadPostorder(data_pointer, depth + 1);

    if(errno == 0)
        ReadText(data_pointer, text);

    return FinishNode(data_pointer, text, left, right, depth);
}

tree_node_t* TreeParsPreorder(char** data_pointer)
{
    if(data_pointer == NULL || *data_pointer == NULL)
    {
        PRINTF_INFORM();
        printf("ERROR\n");
        return NULL;
    }

    return ReadPreorder(data_pointer, 0);
}


tree_node_t* TreeParsInorder(char** data_pointer)
{
    if(data_pointer == NULL || *data_pointer == NULL)
    {
        PRINTF_INFORM();
        printf("ERROR\n");
        return NULL;
    }

    return ReadInorder(data_pointer, 0);
}


tree_node_t* TreeParsPostorder(char** data_pointer)
{
    if(data_pointer == NULL || *data_pointer == NULL)
    {
        PRINTF_INFORM();
        printf("ERROR\n");
        return NULL;
    }

    return ReadPostorder(data_pointer, 0);
}