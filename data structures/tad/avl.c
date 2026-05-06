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

static int get_height(t_node *node){
    if(!node)
        return (0);
    return (node->height);
}

static int get_balance(t_node *node)
{
    if(!node)
        return (0);
    return(get_height(node->left) - get_height(node->right));
}

static void update_height(t_node *node)
{
    int left;
    int right;

    left = get_height(node->left);
    right = get_height(node->right);
    if(left > right)
        node->height = left + 1;
    else
        node->height = right + 1;
}

static t_node *rotate_right(t_node *z){
    t_node *y;
    t_node *t2;

    y = z->left;
    t2 = y->right;
    y->right = z;
    z->left = t2;

    update_height(z);
    update_height(y);
    return(y);
}

static t_node *rotate_left(t_node *z)
{
    t_node *y;
    t_node *t2;

    y = z->right;
    t2 = y->left;
    y->left = z;
    z->right = t2;
    update_height(z);
    update_height(y);
    return(y);
}

static t_node *balance(t_node *node)
{
    int bf;

    update_height(node);
    bf = get_balance(node);
    if(bf == 2)
    {
        if(get_balance(node->left) < 0)
            node->left = rotate_left(node->left);
        return (rotate_right(node));
    }
    if(bf == -2)
    {
        if(get_balance(node->right) > 0)
            node->right = rotate_right(node->right);
        return (rotate_left(node));
    }
    return (node);
}

static t_node *insert_node(t_node *node, void *value, int(*cmp)(void *, void *))
{
    int result;
    if(!node)
        return (create_node(value));
    result = cmp(value, node->value);
    if(result < 0)
        node->left = insert_node(node->left, value, cmp);
    else if(result > 0)
        node->right = insert_node(node->right, value, cmp);
    else
        return (node);
    return (balance(node));
}

t_boolean insert(t_avl *tree, void *value)
{
    if(!tree || !value)
        return (false);
    tree->root = insert_node(tree->root, value, tree->cmp);
    if(!tree->root)
        return (false);
    tree->size++;
    return (true);
}

static t_node *get_min_node(t_node *node){
    while(node->left)
        node = node->left;
    return (node);
}

static t_node *delete_node(t_node *node, void *value, int (*cmp)(void *, void *), void(*del)(void *))
{
    t_node *temp;
    int result;

    if(!node)
        return (NULL);
    result = cmp(value, node->value);
    if(result < 0)
        node->left = delete_node(node->left, value, cmp, del);
    else if (result > 0)
        node->right = delete_node(node->right, value, cmp, del);
    else
    {
        if(!node->left || !node->right)
        {
            if(node->left)
                temp = node->left;
            else
                temp = node->right;
            if(del)
                del(node->value)
            free(node);
            return (temp);
        }
        temp = get_min_node(node->right);
        node->value = temp->value;
        node->right = delete_node(node->right, temp->value, cmp, NULL);
    }
    return (balance(node));
}

t_boolean delete(t_avl *tree, void *value, void (*del)(void *))
{
    if(!tree || !value)
        return (false);
    if(!search(tree, value))
        return (false);
    tree->root = delete_node(tree->root, value, tree->cmp, del);
    tree->size--;
    return (true);
}

t_node    *search(t_avl *tree, void *value)
{
    if (!tree || !value)
        return (NULL);
    return (search_node(tree->root, value, tree->cmp));
}

void    *get_min(t_avl *tree)
{
    t_node    *node;

    if (!tree || !tree->root)
        return (NULL);
    node = tree->root;
    while (node->left)
        node = node->left;
    return (node->value);
}

void    *get_max(t_avl *tree)
{
    t_node    *node;

    if (!tree || !tree->root)
        return (NULL);
    node = tree->root;
    while (node->right)
        node = node->right;
    return (node->value);
}

t_boolean    is_empty(t_avl *tree)
{
    if (!tree || !tree->root)
        return (true);
    return (false);
}

void    inorder(t_node *node, void (*print)(void *))
{
    if (!node)
        return ;
    inorder(node->left, print);
    print(node->value);
    inorder(node->right, print);
}

void    preorder(t_node *node, void (*print)(void *))
{
    if (!node)
        return ;
    print(node->value);
    preorder(node->left, print);
    preorder(node->right, print);
}

void    postorder(t_node *node, void (*print)(void *))
{
    if (!node)
        return ;
    postorder(node->left, print);
    postorder(node->right, print);
    print(node->value);
}

static void    print_node(t_node *node, void (*print)(void *), int depth)
{
    int    i;

    if (!node)
        return ;
    print_node(node->right, print, depth + 1);
    i = 0;
    while (i < depth)
    {
        ft_printf("    ");
        i++;
    }
    print(node->value);
    ft_printf("\n");
    print_node(node->left, print, depth + 1);
}

void    print_tree(t_avl *tree, void (*print)(void *))
{
    if (!tree || !print)
        return ;
    if (!tree->root)
    {
        ft_printf("empty\n");
        return ;
    }
    print_node(tree->root, print, 0);
}