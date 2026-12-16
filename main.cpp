#include "tree_header.h"
#include "acinator.cpp"
#include "e_reader.cpp"
#include "file_reader.cpp"
#include "func.cpp"
#include "tree_print.cpp"

int main(int argc, char* argv[])
{
    assert(argv != NULL);

    // tree_node_t* tree_node_t1 = Newtree_node_t(10);
    // tree_node_t* tree_node_t2 = Newtree_node_t(20);
    // tree_node_t* tree_node_t3 = Newtree_node_t(30);
    // tree_node_t* tree_node_t4 = Newtree_node_t(40);
    // tree_node_t* tree_node_t5 = Newtree_node_t(50);
    // tree_node_t* tree_node_t6 = Newtree_node_t(60);
    // tree_node_t* tree_node_t7 = Newtree_node_t(70);
    // tree_node_t* tree_node_t8 = Newtree_node_t(80);
    // tree_node_t* tree_node_t9 = Newtree_node_t(90);

    tree_node_t* tree_node1 = NewTreeNode("korpus");
    tree_node_t* tree_node2 = NewTreeNode("prepodavatel");
    tree_node_t* tree_node3 = NewTreeNode("novyy korpus");
    tree_node_t* tree_node4 = NewTreeNode("zhivotnoe");
    tree_node_t* tree_node5 = NewTreeNode("otlichno prepodayot algem u fpmi");
    tree_node_t* tree_node6 = NewTreeNode("dlya zaniyatiy sportom");
    tree_node_t* tree_node7 = NewTreeNode("yarkie steny");
    tree_node_t* tree_node8 = NewTreeNode("1.5");
    tree_node_t* tree_node9 = NewTreeNode("tarakan");

    // LinkLeft(tree_node_t1, tree_node_t2);
    // LinkLeft(tree_node_t2, tree_node_t3);
    // LinkLeft(tree_node_t3, tree_node_t4);
    // LinkRight(tree_node_t3, tree_node_t5);
    // LinkRight(tree_node_t2, tree_node_t6);
    // LinkLeft(tree_node_t6, tree_node_t7);
    // LinkRight(tree_node_t6, tree_node_t8);
    // LinkRight(tree_node_t1, tree_node_t9);

    LinkLeft(tree_node1, tree_node2);
    LinkRight(tree_node1, tree_node3);
    LinkLeft(tree_node2, tree_node4);
    LinkRight(tree_node2, tree_node5);
    LinkLeft(tree_node3, tree_node6);
    LinkRight(tree_node3, tree_node7);
    LinkLeft(tree_node4, tree_node8);
    LinkRight(tree_node4, tree_node9);

        FL file1 = {0};

    TreeMakeFailAndRecords(&file1);

    if(AkinatorConstructTree(tree_node1, tree_node1, &file1) == NULL)
    {
        printf("Ошибка работы акинатора\n");
    }

    FILE *file_txt = fopen("tree_code.txt", "w");

    if (file_txt == NULL)
    {
        printf("Не удалось открыть tree_code.txt");

        DeleteTreeNode(tree_node1);

        return 1;
    }

    TreePrintfPreorder(tree_node1, file_txt);

    if (ferror(file_txt))
    {
        fprintf(stderr, "Ошибка записи в tree_code.txt\n");

        fclose(file_txt);
        DeleteTreeNode(tree_node1);

        return 1;
    }

    if (fclose(file_txt) != 0)
    {
        printf("Ошибка закрытия tree_code.txt");

        DeleteTreeNode(tree_node1);

        return 1;
    }

        FILE *html_file = fopen("tree_dump.html", "w");

    if (html_file == NULL)
    {
        perror("Не удалось открыть tree_dump.html");

        DeleteTreeNode(tree_node1);

        return 1;
    }

    TreeMakeHTML(tree_node1, NULL, &file1, html_file);

    if (fclose(html_file) != 0)
    {
        perror("Ошибка закрытия tree_dump.html");

        DeleteTreeNode(tree_node1);

        return 1;
    }

    tree_node1 = DeleteTreeNode(tree_node1);

    return 0;
}
