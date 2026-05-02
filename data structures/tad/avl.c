#include "avl.h"

t_node *create_node(void *value)
{
    t_node *node;
    if(!value)
        return (NULL);
    node = malloc(sizeof(t_node));
    if(!node)
        return (NULL);
    node->value = value;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    return (node);
}

t_avl *create_tree(int (*cmp)(void *, void *))
{
    t_avl *tree;
    if(!cmp)
        return (NULL);
    tree = malloc(sizeof(t_avl));
    if(!tree)
        return (NULL);
    tree->root = NULL;
    tree->size = 0;
    tree->cmp = cmp;
    return (tree);
}

static void destroy_nodes(t_node *node, void (*del)(void *))
{
    if(!node)
        return ;
    destroy_nodes(node->left, del);
    destroy_nodes(node->right, del);
    if(del)
        del(node->value);
    free(node);
}

void destroy_tree(t_avl *tree, void (*del)(void *))
{
    if(!tree)
        return ;
    destroy_nodes(tree->root, del);
    free(tree);
}

