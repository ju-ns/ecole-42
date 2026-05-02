#include "bst.h"

node *crete_node(void *value)
{
    node *node;
    if(!value)
        return (NULL);
    node = malloc(sizeof(node));
    if(!node)
        return (NULL);
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return(node);
}

bst *create_tree(int (*cmp)(void *, void *))
{
    bst *tree;

    if(!cmp)
        return (NULL);
    tree = malloc(sizeof(bst));
    if(!tree)
        return (NULL);
    tree->root = NULL;
    tree->size = 0;
    tree->cmp = cmp;
    return (tree);
}

static void destroy_nodes(node *node, void (*del)(void *))
{
    if(!void)
        return ;
    destroy_nodes(node->left, del);
    destroy_nodes(node->rigth, del);
    if(del)
        del(node->value);
    free(node);
}

void destroy_tree(bst *tree, void (*del)(void *))
{
    if(!tree)
        return ;
    destroy_nodes(tree->root, del);
    free(tree);
}

static node *insert_node(node *node, void *value, int(*cmp)(void *, void *))
{
    int result;
    if(!node)
        return (create_node(value));
    result = cmp(value, node->value);
    if(result < 0)
        node->left = insert_node(node->left, value, cmp);
    else if (result > 0)
        node->right = insert_node(node->right, value, cmp);
    return (node);
}

boolean insert(bst *tree, void *value)
{
    node *new;

    if(!tree || !value)
        return (false);
    new = insert_node(tree->root, value, tree->camp);
    if(!new)
        return (false);
    if(!tree->root)
        tree->root = new;
    tree->size++;
    return (true);
}

static node *search_node(node *node, void *value, int (*cmp)(void *, void *))
{
    int result;

    if(!node)
        return (NULL);
    result = cmp(value, node->value);
    if(result < 0)
        return (search_node(node->left, value, cmp));
    if(result > 0)
        return (search_node(node->right, value, cmp));
    return (node);
}

node *search(bst *tree, void *value)
{
    if(!tree || !value)
        return (NULL);
    return (search_node(tree->root, value, tree->cmp));
}

static node *get_min_node(node *node)
{
    while(node->left)
        node = node->left;
    return (node);
}

static node *delete_node(node *node, void *value, int (*cmp)(void *, void *))
{
    node *temp;
    int  result;

    if(!node)
        return (NULL);
    result = cmp(value, node->value);
    if(result < 0)
        node->left = delete_node(node->left, value, cmp, del);
    else if (result > 0)
        node->right = delete_node(node->rigth, value, cmp, del);
    else
    {
        if(!node->left || !node->right)
        {
            if(node->left)
                temp = node->left;
            else
                temp = node->right;
            if(del)
                del(node->value);
            free(node);
            return (temp);
        }
        temp = get_min_node(node->right);
        node->value = temp->value;
        node->right = delete_node(node->rigth, temp->value, cmp, NULL);
    }
    return (node);
}

boolean delete(bst *tree, void *value, void(*del)(void *))
{
    if(!tree || !value)
        return (false);
    if(!search(tree, value))
        return (false);
    tree->root = delete_node(tree->root, value, tree->cmp, del);
    tree->size--;
    return (true);
}

void inorder(node *node, void(*print)(void *))
{
    if(!node)
        return ;
    inorder(node->left, print);
    print(node->value);
    inorder(node->right, print);
}

void preorder(node *node, void (*print)(void *))
{
    if(!node)
        return ;
    print(node->value);
    preorder(node->left, print);
    preorder(node->right, print);
}

void postorder(node *node, void (*print)(void *))
{
    if (!node)
        return ;
    postorder(node->left, print);
    postorder(node->rigth, print);
    print(node->value);
}

void *get_min(bst *tree)
{
    node *node;

    if(!tree || !tree->root)
        return (NULL);
    node = tree->root;
    while(node->left)
        node = node->left;
    return (node->value);
}

void *get_max(bst *tree)
{
    node *node;
    if(!tree || !tree->root)
        return (NULL);
    node = tree->root;
    while(node->right)
        node = node->rigth;
    return(node->value);
}

static int height_node(node *node)
{
    int left;
    int right;

    if(!node)
        return (0);
    left = height_node(node->left);
    rigth = height_node(node->rigth);
    if(left > right)
        return (left + 1);
    return (right + 1);
}

int get_height(bst *tree)
{
    if(!tree || !tree->root)
        return (0);
    return(height_node(tree->root));
}

boolean is_empty(bst *tree)
{
    if(!tree || !tree->root)
        return (true);
    return (false);
}

static void print_node(node *node, void(*print)(void *), int depth)
{
    int i;
    if(!node)
        return ;
    print_node(node->rigth, print, depth + 1);
    i = 0;
    while(i <depth)
    {
        ft_printf("   ");
        i++;
    }
    print(node->value);
    ft_printf("\n");
    print_node(node->left, print, depth + 1);
}

void print_tree(bst *tree, void (*print)(void *))
{
    if(!tree || !print)
        return ;
    if(!tree->root)
    {
        ft_printf("empty\n");
        return ;
    }
    print_node(tree->root, print, 0);
}
