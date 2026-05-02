#include "stack.h"

node *create_node(void *value)
{
    node *new_node;

    new_node = malloc(sizeof(struct node));

    if(!new_node)
        return (NULL);
    new_node->value = value;
    new_node->next = NULL;
    return (new_node);
}

t_stack *create_stack(void)
{
    t_stack *new_stack;

    new_stack = malloc(sizeof(struct t_stack));
    if(!new_stack)
        return (NULL);
    new_stack->top = NULL;
    new_stack->base = NULL;
    new_stack->size = 0;
    return (new_stack);
}

void clear_stack(t_stack *stack, void(*del)(void *))
{
    if(!stack)
        return ;
    node *temp;

    temp = stack->base;
    while(temp)
    {
        if(del)
            del(temp->value);
        free(temp);
        temp = temp->next;
    }
    stack->top = NULL;
    stack->base = NULL;
    stack->size = 0;
}

void destroy_stack(t_stack *stack, void(*del)(void *))
{
    if(!stack)
        return ;
    node *temp;

    temp = stack->base;
    while(temp)
    {
        if(del)
            del(temp->value);
        free(temp);
        temp = temp->next;
    }
    free(stack);
}

node *pop(t_stack *stack)
{
    node *temp;
    node *before;

    if(!stack || stack->size == 0)
        return (NULL);
    temp = stack->top;
    if(stack->size == 1)
    {
        stack->top = NULL;
        stack->base = NULL;
    }
    else
    {
        before = stack->base;
        while(before->next != temp)
            before = before->next;
        before->next = NULL;
        stack->top = before;
    }
    temp->next = NULL;
    stack->size--;
    return (temp);
}

t_boolean push(t_stack *stack, void *value)
{
    node *new_node;

    if(!stack)
        return (false);
    new_node = create_node(value);
    if(!new_node)
        return (false);
    if(stack->size == 0)
    {
        stack->base = new_node;
        stack->top = new_node;
    }
    else
    {
        stack->top->next = new_node;
        stack->top = new_node;
    }
    stack->size++;
    return (true);
}

node *peek(t_stack *stack)
{
    if(!stack || stack->size == 0)
        return (NULL);   
    return(stack->top);
}

int get_size(t_stack *stack)
{
    if(!stack)
        return (-1);
    return(stack->size);
}

void print_stack(t_stack *stack, void(*print)(void *))
{
    node *temp;

    temp = stack->base;
    while(temp)
    {
        print(temp->value);
        temp = temp->next;
    }
}


void print_all_stack(t_stack *stack, void(*print)(void *))
{
    if(!stack)
        return ;
    if(stack->size == 0)
    {
        ft_printf("Base: null\n");
        ft_printf("Top: null\n");
    }
    else
    {
        ft_printf("Base: \n");
        print(stack->base->value);
        ft_printf("Top: \n");
        print(stack->top->value);
    }
    ft_printf("Size: %d\n", stack->size);
    ft_printf("Stack: \n");
    if(stack->size == 0)
        ft_printf("empty");
    else
        print_stack(stack, print); 
}

t_boolean is_empty(t_stack *stack)
{
    if(!stack || stack->size == 0)
        return (true);
    return (false);  
}
