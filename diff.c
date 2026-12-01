#include "diff.h"

tree_node_t* diff( tree_node_t *node )
{
    if (node == NULL)
        return NULL;
    switch (node->type)
    {
        case NUM:
            return _NUM(0);
        case VAR:
            if (node->value.var == 'x')
                return _NUM(1);
            return _NUM(0);
        case OP:
            switch (node->value.op)
            {
                case ADD:
                    return _ADD(_DL, _DR);
                    break;
                case SUB:
                    return _SUB(_DL, _DR);
                    break;
                case MUL:
                    return _ADD(_MUL(_CL, _DR), _MUL(_CR, _DL));
                    break;
                case DIV:
                    return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_DR, _CL)), _MUL(_CL, _CL));
                    break;
                case POW:
                    return _MUL(_POW(_CL, _CR), _ADD(_DIV(_MUL(_DL, _CR), _CL), _MUL(_LN(_CL), _DR)));
                    break;
                case SIN:
                    return _MUL(_DR, _COS(_CR));
                case COS:
                    return _SUB(_NUM(0), _MUL(_DR, _SIN(_CR)));
                case LN:
                    return _DIV(_DR, _CR);
                default:
                    break;
            }
            break;
        default:
            break;
    }

    return NULL;
}

void simplify_tree( tree_node_t *node )
{
    hash_t prev = tree_hash(node);
    do{
        prev = tree_hash(node);
        solve_const(node);
        solve_neutral_elements(node);
    } while (tree_hash(node) != prev);

    return;
}

void solve_const( tree_node_t *node )
{
    if (node == NULL)
        return;
    solve_const(node->left);
    solve_const(node->right);

    if (node->type == OP)
    {
        double res = 0;
        if (node->right->type == NUM && node->left->type == VAR)
        {
            switch (node->value.op)
            {
                case SIN:
                    res = sin(node->right->value.num);
                    break;
                case COS:
                    res = cos(node->right->value.num);
                    break;
                case LN:
                    res = log(node->right->value.num);
                    break;
                default:
                    return;
            }
        }
        else if (node->right->type == NUM && node->left->type == NUM)
        {
            switch (node->value.op)
            {
                case ADD:
                    res = node->left->value.num + node->right->value.num;
                    break;
                case SUB:
                    res = node->left->value.num - node->right->value.num;
                    break;
                case MUL:
                    res = node->left->value.num * node->right->value.num;
                    break;
                case DIV:
                    res = node->left->value.num / node->right->value.num;
                    break;
                case POW:
                    res = pow(node->left->value.num, node->right->value.num);
                    break;
                default:
                    return;
            }
        }
        else
            return;

        destroy_node(&node->left);
        destroy_node(&node->right);

        node->type = NUM;
        node->value.num = res;

        return;
    }

    return;
}

__attribute__((no_sanitize_address))
void solve_neutral_elements( tree_node_t *node )
{
    if (node == NULL)
        return;

    solve_neutral_elements(node->left);
    solve_neutral_elements(node->right);

    if (node->type == OP)
    {
        if (node->value.op == ADD)
        {

            if (node->left->type == NUM && node->left->value.num == 0)
            {
                destroy_node(&node->left);
                tree_node_t *right = node->right;
                *node = *(node->right);
                free(right);

                return;
            }
            else if (node->right->type == NUM && node->right->value.num == 0)
            {
                destroy_node(&node->right);
                tree_node_t *left = node->left;
                *node = *(node->left);
                free(left);

                return;
            }
        }
        else if (node->value.op == MUL || node->value.op == POW)
        {
            if (node->left->type == NUM && node->left->value.num == 1)
            {
                destroy_node(&node->left);
                //free(node->right);
                tree_node_t *right = node->right;
                *node = *(node->right);
                free(right);

                return;
            }
            else if (node->right->type == NUM && node->right->value.num == 1)
            {
                destroy_node(&node->right);
                tree_node_t *left = node->left;
                //free(node->left);
                *node = *(node->left);
                free(left);

                return;
            }
        }
    }

    return;
}

void tex_dump_tree( tree_node_t *root )
{
    FILE *output_file = fopen("diff.tex", "w");
    if (output_file == NULL)
    {
        printf("can't open tex file\n");
        return;
    }
    fprintf(output_file, "\\documentclass{article}\n");
    fprintf(output_file, "\\usepackage{amsmath}\n");
    fprintf(output_file, "\\begin{document}\n$");

    tex_dump_node(root, output_file, 0);

    fprintf(output_file, "$\n\\end{document}\n");
    fclose(output_file);

    system("latexmk -xelatex diff.tex");
    system("latexmk -c -xelatex diff.tex");

    return;
}

void tex_dump_node( tree_node_t *node, FILE *file, int parent_priority )
{
    if (node == NULL)
        return;

     switch (node->type)
     {
        case VAR:
            fprintf(file, "%c", node->value.var);
            break;
        case NUM:
            fprintf(file, "%lg", node->value.num);
            break;
        case OP:
        {
            int priority = op_priority(node->value.op);
            if (priority < parent_priority)
                fprintf(file, "(");
            switch (node->value.op)
            {
                case ADD:
                case SUB:
                    tex_dump_node(node->left, file, priority);
                    fprintf(file, " %s ", (char*)&node->value.op);
                    tex_dump_node(node->right, file, priority);
                    break;
                case MUL:
                    tex_dump_node(node->left, file, priority);
                    fprintf(file, " \\cdot ");
                    tex_dump_node(node->right, file, priority);
                    break;
                case DIV:
                    fprintf(file, "\\frac{");
                    tex_dump_node(node->left, file, priority);
                    fprintf(file, "}{");
                    tex_dump_node(node->right, file, priority);
                    fprintf(file, "}");
                    break;
                case POW:
                    tex_dump_node(node->left, file, priority);
                    fprintf(file, "^{");
                    tex_dump_node(node->right, file, priority);
                    fprintf(file, "}");
                    break;
                case SIN:
                case COS:
                case LN:
                    fprintf(file, "\\%s ", (char*)&(node->value.op));
                    tex_dump_node(node->right, file, priority);
                    break;
                default:
                    break;
            }
            if (priority < parent_priority)
                fprintf(file, ")");
            break;
        }
        default:
            break;
     }
}

int op_priority( op_t op )
{
    switch (op)
    {
        case ADD:
        case SUB:
            return 1;

        case MUL:
        case DIV:
            return 2;

        case SIN:
        case COS:
        case LN:
        case POW:
            return 3;

        default:
            return 0;
    }
}

hash_t tree_hash( tree_node_t *node )
{
    if (node == NULL)
        return 0;
    return *(hash_t*)(&node->value) + (tree_hash(node->left) << 5) + (tree_hash(node->right) << 5);
}
