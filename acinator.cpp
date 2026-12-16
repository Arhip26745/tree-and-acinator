#include "tree_header.h"

bool InputLine(const char* prompt, char* buffer, size_t buffer_size)
{
    assert(buffer != NULL);
    assert(prompt != NULL);

    for(;;)
    {
        printf("%s", prompt);
        fflush(stdout);

        if(!fgets(buffer, (int)buffer_size, stdin))
            return false;

        size_t length = strcspn(buffer, "\r\n");
        if(buffer[length] != '\0')
        {
            buffer[length] = '\0';
            if(length != 0)
                return true;
        }
        
        else
        {
            int ch = getchar();
            if(ch == '\n' || ch == EOF)
                return length != 0;
            while(ch != '\n' && ch != EOF)
                ch = getchar();
            printf("Строка слишком длинная. Повторите ввод.\n");
        }
    }
}

int AskYesNo(const char* prompt)
{
    char answer[MAX_SIZE];

    while(InputLine(prompt, answer, sizeof(answer)))
    {
        if(!strcmp(answer, "yes"))
                return 1;
        if(!strcmp(answer, "no"))
                return 0;
        printf("Введите yes/no.\n");
    }
    return -1;
}

tree_node_t* CreateNewAnswerAkinator(tree_node_t* tree_node_now)
{
    PRINTF_DBG("#--------start CreateNewAnswerAkinator--------#\n");

    if(!tree_node_now || tree_node_now->left || tree_node_now->right)
    {
        errno = EINVAL;
        return NULL;
    }

    char answer[MAX_SIZE], question[MAX_SIZE];

    if(!InputLine("Какой объект вы загадали? ", answer, sizeof(answer)) ||
    !InputLine("Вопрос, отличающий его от старого объекта: ", question, sizeof(question)))
        return NULL;

    int yes = AskYesNo("Для нового объекта ответ на этот вопрос — да? ");
    if(yes < 0)
        return NULL;

    tree_node_t* old_answer = NewTreeNode(tree_node_now->elem_tree);
    tree_node_t* new_answer = NewTreeNode(answer);
    tree_node_t* question_node = NewTreeNode(question);

    if(!old_answer || !new_answer || !question_node)
    {
        DeleteTreeNode(old_answer);
        DeleteTreeNode(new_answer);
        DeleteTreeNode(question_node);
        return NULL;
    }

    free(tree_node_now->elem_tree);
    tree_node_now->elem_tree = question_node->elem_tree;
    free(question_node);

    LinkLeft(tree_node_now, yes ? new_answer : old_answer);
    LinkRight(tree_node_now, yes ? old_answer : new_answer);

    return tree_node_now;
}

tree_node_t* AkinatorConstructTree(tree_node_t* tree_node, tree_node_t* tree_node_now, const FL* file)
{
    PRINTF_DBG("#--------start AkinatorConstructTree--------#\n");

    (void)file;

    assert(tree_node != NULL);
    assert(tree_node_now != NULL);

    while(tree_node_now->left || tree_node_now->right)
    {
        if(!tree_node_now->left || !tree_node_now->right)
        {
            errno = EINVAL;
            return NULL;
        }

        printf("%s\n", tree_node_now->elem_tree);

        int answer = AskYesNo("Ответ (yes/no): ");

        if(answer < 0)
            return tree_node;
        
        if(answer)
                tree_node_now = tree_node_now->left;
        else
                tree_node_now = tree_node_now->right;
    }

    printf("Это %s?\n", tree_node_now->elem_tree);
    int answer = AskYesNo("Ответ (yes/no): ");

    if(answer < 0)
        return tree_node;

    if(answer)
        printf("Угадал!\n");
    
    else if(CreateNewAnswerAkinator(tree_node_now) == NULL)
        return NULL;

    return tree_node;
}

        
    