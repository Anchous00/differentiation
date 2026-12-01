#include <stdio.h>
#include <math.h>
#include "tree.h"

tree_node_t* diff( tree_node_t *node );

void solve_neutral_elements( tree_node_t *node );
void solve_const( tree_node_t *node );
void simplify_tree( tree_node_t *node );
hash_t tree_hash( tree_node_t *node );

void tex_dump_tree( tree_node_t *root );
void tex_dump_node( tree_node_t *node, FILE *file, int parent_priority );
int op_priority( op_t op );
