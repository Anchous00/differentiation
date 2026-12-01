#include "diff.h"


int main( void )
{
    system("rm -f logs/*.gv");
    system("rm -f logs/*.svg");

    //tree_node_t *root = _MUL(_DIV(_NUM(2), _VAR('x')), _VAR('x'));
    tree_node_t *diff_tree = NULL;
    //tree_node_t *root = _COS(_SIN(_VAR('x')));
    //tree_node_t *root = _POW(_VAR('x'), _NUM(2));
    //tree_node_t *root = _COS(_NUM(1.5707));
    //tree_node_t *root = _LN(_VAR('x'));
    //tree_node_t *root = _ADD(_VAR('x'), _NUM(1));
    //tree_node_t *root = _POW(_VAR('x'), _VAR('x'));
    tree_node_t *root = _COS(_MUL(_VAR('x'), _VAR('x')));

    //tree_node_t *root = _POW(_NUM(1), _NUM(1));
    //tree_node_t *root = _ADD(_ADD(_NUM(1), _VAR('x')), _VAR('x'));


    char c = 0;

    printf("q - quit\n1 - start session\n2 - save tree\n3 - load tree\n4 - draw tree\n5 - diff tree\n6 - save diff\n7 - tex diff\n9 - superhlop\n");

    while ((c = (char)getchar()))
    {
        switch (c)
        {
            case 'q':
                destroy_node(&root);
                printf("root freed\n");
                printf("pointer %p root %p\n", diff_tree, root);
                destroy_node(&diff_tree);
                return 0;
                break;
            case '2':
                save_tree(root, "furry.txt");
                break;
            case '3':
                load_tree(&root, "furry.txt");
                break;
            case '4':
                log_file_open("log.html");
                tree_draw_graph(root);
                log_file_close();

                system("xdg-open log.html");
                //log_file_open("log.html");
                break;
            case '5':
                destroy_node(&diff_tree);
                diff_tree = diff(root);
                log_file_open("log.html");
                tree_draw_graph(diff_tree);
                log_file_close();
                system("xdg-open log.html");
                break;
            case '6':
                save_tree(diff_tree, "furry.txt");
                break;
            case '7':
                tex_dump_tree(diff_tree);
                break;
            case '9':
                simplify_tree(diff_tree);
                log_file_open("log.html");
                tree_draw_graph(diff_tree);
                log_file_close();
                system("xdg-open log.html");
                break;
            default:
                break;
        }
    }

    destroy_node(&root);
    destroy_node(&diff_tree);

    return 0;
}



