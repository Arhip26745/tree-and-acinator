#include "tree_header.h"

//--------------------------------------------------------------------------------------//


void PrintText(FILE* file_order, const char* text)
{
    fprintf(file_order, "\"");

    for(size_t i = 0; text[i] != '\0'; i++)
    {
        char symbol = text[i];

        if(symbol == '"' || symbol == '\\')
            fprintf(file_order, "\\%c", symbol);

        else if(symbol == '\n')
            fprintf(file_order, "\\n");

        else if(symbol == '\r')
            fprintf(file_order, "\\r");

        else if(symbol == '\t')
            fprintf(file_order, "\\t");

        else
            fprintf(file_order, "%c", symbol);
    }

    fprintf(file_order, "\"");
}


void TreePrintfPreorder(const tree_node_t* tree_node, FILE* file)
{
    assert(file != NULL);

    if(tree_node == NULL)
    {
        fprintf(file, "()");
        return;
    }

    fprintf(file, "(");

    PrintText(file, tree_node->elem_tree);
    TreePrintfPreorder(tree_node->left, file);
    TreePrintfPreorder(tree_node->right, file);

    fprintf(file, ")");
}


void TreePrintfInorder(const tree_node_t* tree_node, FILE* file)
{
    assert(file != NULL);

    if(tree_node == NULL)
    {
        fprintf(file, "()");
        return;
    }

    fprintf(file, "(");

    TreePrintfInorder(tree_node->left, file);
    PrintText(file, tree_node->elem_tree);
    TreePrintfInorder(tree_node->right, file);

    fprintf(file, ")");
}


void TreePrintfPostorder(const tree_node_t* tree_node, FILE* file)
{
    assert(file != NULL);

    if(tree_node == NULL)
    {
        fprintf(file, "()");
        return;
    }

    fprintf(file, "(");

    TreePrintfPostorder(tree_node->left, file);
    TreePrintfPostorder(tree_node->right, file);
    PrintText(file, tree_node->elem_tree);

    fprintf(file, ")");
}

void TreeMakeFailAndRecords(FL* file)
{
    PRINTF_DBG("#--------start ListMakeFile--------#\n");

    assert(file != NULL);

    static size_t counter = 0;
    counter++;

    int dot = mkdir("tree_history_tree_node_t_dot", S_IRWXU | S_IRWXG | S_IRWXO);
    
    int png = mkdir("tree_history_tree_node_t_png", S_IRWXU | S_IRWXG | S_IRWXO);

    time_t rawtime;
    time(&rawtime);
    struct tm* time_info = localtime(&rawtime);

    strftime(file->time_filename, sizeof(file->time_filename), "%Y.%m.%d_%H.%M.%S", time_info);

    snprintf(file->dot_filename, sizeof(file->dot_filename), 
             "tree_history_tree_node_t_dot/tree_dump_graph_%s.%zu.dot", file->time_filename, counter);

    snprintf(file->png_filename, sizeof(file->png_filename),
             "tree_history_tree_node_t_png/tree_dump_graph_%s.%zu.png", file->time_filename, counter);


    PRINTF_DBG("#--------end ListMakeFile--------#\n");
}

size_t TreeDepth(const tree_node_t* tree_node_t, size_t tree_depth)
{
    PRINTF_DBG("#--------start TreeDFS--------#\n");

    assert(tree_node_t != NULL);

    if(tree_node_t->distance_to_the_root > tree_depth)
        tree_depth = tree_node_t->distance_to_the_root;

    if(tree_node_t->left != NULL)
        tree_depth = TreeDepth(tree_node_t->left, tree_depth);

    if(tree_node_t->right != NULL)
        tree_depth = TreeDepth(tree_node_t->right, tree_depth);

    PRINTF_DBG("#--------end TreeDFS--------#\n");

    return tree_depth;
}

// void TreeDumptree_node_tDot(const tree_node_t* tree_node_t, const tree_node_t* tree_node_t_now, FILE* file_dot)
// {
//     PRINTF_DBG("#--------start TreeDumptree_node_tDot--------#\n");

//     assert(tree_node_t != NULL);
//     assert(file_dot != NULL);

//     if(tree_node_t == tree_node_t_now)
//     {
//         fprintf(file_dot, "   \"V%p\" [label = \"{elem:" "\"" TREE_ELEM_FORMAT "\"" "| IP: %p| {IP L: %p | IP R: %p} | IP P: %p | distance: %zu}\"; fillcolor = \"#9ba344\"; color = \"#585114\"];\n",
//                 (void*) tree_node_t, tree_node_t->elem_tree, (void*) tree_node_t, (void*) tree_node_t->left, (void*) tree_node_t->right, (void*) tree_node_t->parent, tree_node_t->distance_to_the_root);

//         fprintf(file_dot, "   { rank = same; \"V%p\"; V%zu; };\n", tree_node_t, tree_node_t->distance_to_the_root);
//     }

//     else 
//     {
//         fprintf(file_dot, "   \"V%p\" [label = \"{elem:" "\"" TREE_ELEM_FORMAT "\"" "| IP: %p| {IP L: %p | IP R: %p} | IP P: %p | distance: %zu}\"; fillcolor = \"#f2f3e8\"; color = \"#585114\"];\n",
//                 (void*) tree_node_t, tree_node_t->elem_tree, (void*) tree_node_t, (void*) tree_node_t->left, (void*) tree_node_t->right, (void*) tree_node_t->parent, tree_node_t->distance_to_the_root);

//         fprintf(file_dot, "   { rank = same; \"V%p\"; V%zu; };\n", tree_node_t, tree_node_t->distance_to_the_root);
//     }

//     if(tree_node_t->left != NULL)
//     {
//         fprintf(file_dot, "   \"V%p\" -> \"V%p\" [xlabel = \"L\"];\n", (void*) tree_node_t, (void*) tree_node_t->left);

//         TreeDumptree_node_tDot(tree_node_t->left, tree_node_t_now, file_dot);
//     }

//     if(tree_node_t->right != NULL)
//     {
//         fprintf(file_dot, "   \"V%p\" -> \"V%p\" [xlabel = \"R\"];\n", (void*) tree_node_t, (void*) tree_node_t->right);

//         TreeDumptree_node_tDot(tree_node_t->right, tree_node_t_now, file_dot);
//     }

//     PRINTF_DBG("#--------end TreeDumptree_node_tDot--------#\n");
// }

void TreeDumpTreeNodeDot(const tree_node_t* tree_node, const tree_node_t* tree_node_now, FILE* file_dot)
{
    PRINTF_DBG("#--------start TreeDumptree_node_tDot--------#\n");

    assert(tree_node != NULL);
    assert(file_dot != NULL);

    if(tree_node == tree_node_now)
    {
        fprintf(file_dot, "   \"V%p\" [label = \"{elem: " TREE_ELEM_FORMAT " | IP:"
                " %p| {IP L: %p | IP R: %p} | IP P: %p | distance: %zu}\"; "
                "fillcolor = \"#9ba344\"; color = \"#585114\"];\n",
               (void*) tree_node, tree_node->elem_tree, (void*) tree_node, (void*) tree_node->left, (void*) tree_node->right, 
               (void*) tree_node->parent, tree_node->distance_to_the_root);

        // fprintf(file_dot, "    \"V%p\" [label = \"" TREE_ELEM_FORMAT "\"; fillcolor = \"#9ba344\"; color = \"#585114\"];\n", (void*) tree_node_t, tree_node_t->elem_tree);

        fprintf(file_dot, "   { rank = same; \"V%p\"; V%zu; };\n", tree_node, tree_node->distance_to_the_root);
    }

    else 
    {
        fprintf(file_dot, "   \"V%p\" [label = \"{elem: " TREE_ELEM_FORMAT " | IP:"
                "%p| {IP L: %p | IP R: %p} | IP P: %p | distance: %zu""}\"; fillcolor = \"#f2f3e8\"; color = \"#585114\"];\n",
                (void*) tree_node, tree_node->elem_tree , (void*) tree_node, (void*) tree_node->left,
                (void*) tree_node->right, (void*) tree_node->parent, tree_node->distance_to_the_root);

        // fprintf(file_dot, "    \"V%p\" [label = \"" TREE_ELEM_FORMAT "\"; fillcolor = \"#f2f3e8\"; color = \"#585114\"];\n", (void*) tree_node_t, tree_node_t->elem_tree);

        fprintf(file_dot, "   { rank = same; \"V%p\"; V%zu; };\n", tree_node, tree_node->distance_to_the_root);
    }

    if(tree_node->left != NULL)
    {
        // fprintf(file_dot, "   \"V%p\" -> \"V%p\" [xlabel = \"L\"];\n", (void*) tree_node_t, (void*) tree_node_t->left);

        fprintf(file_dot, "   \"V%p\" -> \"V%p\" [xlabel = \"YES\"; color = \"#52c325\"];\n", (void*) tree_node, (void*) tree_node->left);

        TreeDumpTreeNodeDot(tree_node->left, tree_node_now, file_dot);
    }

    if(tree_node->right != NULL)
    {
        // fprintf(file_dot, "   \"V%p\" -> \"V%p\" [xlabel = \"R\"];\n", (void*) tree_node_t, (void*) tree_node_t->right);

        fprintf(file_dot, "   \"V%p\" -> \"V%p\" [xlabel = \"NO\"; color = \"#d22929\"];\n", (void*) tree_node, (void*) tree_node->right);

        TreeDumpTreeNodeDot(tree_node->right, tree_node_now, file_dot);
    }

    PRINTF_DBG("#--------end TreeDumptree_node_tDot--------#\n");
}


void TreeFprintfHadingDot(FILE* dot_fp, const FL* file)
{

    fprintf(dot_fp, "digraph \"Arhip %s\"\n{\n", file->time_filename);
    fprintf(dot_fp, "   splines = ortho;\n");
    fprintf(dot_fp, "   nodesep = 0.6;\n");
    fprintf(dot_fp, "   ranksep = 1.0;\n");
    fprintf(dot_fp, "   rankdir = TB;\n");
    fprintf(dot_fp, "   node [shape = Mrecord; style = filled;];\n");
    fprintf(dot_fp, "   edge [color = \"#071fa7\"];\n\n");
}

void TreeAuxiliary(FILE* dot_fp, size_t tree_depth)
{
    assert( dot_fp != NULL);
    
    for(size_t i = 0; i <= tree_depth; i++)
    {
        fprintf(dot_fp, "   V%zu [label = \"\", shape = point, style = invis, width = 0.01, height = 0.01];\n", i);
    }

    for(size_t i = 0; i < tree_depth; i++)
    {
        fprintf(dot_fp, "   V%zu -> V%zu [style = invis];\n", i, i + 1);
    }
}

void TreeMakePngDump(const char* dot_file, const char* png_file)
{
    assert(dot_file != NULL);
    assert(png_file != NULL);

    char command[MAX_SIZE] = {0};

    snprintf(command, sizeof(command), "dot -Tpng \"%s\" -o \"%s\"",
            dot_file, png_file);

    if (system(command) != 0)  
        fprintf(stderr, "Не удалось создать PNG-файл\n");
}

void TreeDumpDotAndPng(const tree_node_t* tree_node, const tree_node_t* tree_node_now, const FL* file)
{
    PRINTF_DBG("#--------start TreeDumpDot--------#\n");

    assert(tree_node != NULL);
    assert(file != NULL);

    FILE* dot_fp = fopen(file->dot_filename, "w");
    assert(dot_fp != NULL);

    size_t tree_depth = TreeDepth(tree_node, tree_node->distance_to_the_root);

    TreeFprintfHadingDot(dot_fp, file);

    TreeAuxiliary(dot_fp, tree_depth);

    TreeDumpTreeNodeDot(tree_node, tree_node_now, dot_fp);

    fprintf(dot_fp, "}\n");

    fclose(dot_fp);

    TreeMakePngDump(file->dot_filename, file->png_filename);
    
    PRINTF_DBG("#--------end TreeDumpDot--------#\n");
}


void TreeMakeHTML(const tree_node_t* tree_node, const tree_node_t* tree_node_now, const FL* file_time, FILE* html_file)
{
    assert(tree_node != NULL);
    assert(file_time != NULL);
    assert(html_file != NULL);

    fprintf(html_file, "<pre>\n");
    fprintf(html_file, "//////////////////////////////////////////////////////\n");
    FPRINTF_INFORM(html_file);
    fprintf(html_file, "NEW DUMP\n");
    fprintf(html_file, "//////////////////////////////////////////////////////\n");

    TreeDumpDotAndPng(tree_node, tree_node_now, file_time);

    fprintf(html_file, "<img src=\"%s\" alt=\"Графическое дерево\" style=\"max-width:100%%;height:auto;\">\n", file_time->png_filename);
    fprintf(html_file, "</pre>\n");

    printf("All good, HTML file written\n");

}