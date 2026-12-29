#include "push_swap.h"

static void	rotate_both(t_stack_node **a, t_stack_node **b,
		t_stack_node *node)
{
	while (*a != node->target_node && *b != node)
		rr(a, b, false);
	set_current_position(*a);
	set_current_position(*b);
}

static void	reverse_rotate_both(t_stack_node **a, t_stack_node **b,
		t_stack_node *node)
{
	while (*a != node->target_node && *b != node)
		rrr(a, b, false);
	set_current_position(*a);
	set_current_position(*b);
}


void	finish_rotation(t_stack_node **stack, t_stack_node *top_node,
		char name)
{
	while (*stack != top_node)
	{
		if (name == 'a' && top_node->above_median)
			ra(stack, false);
		else if (name == 'a')
			rra(stack, false);
		else if (top_node->above_median)
			rb(stack, false);
		else
			rrb(stack, false);
	}
}

static void	move_nodes(t_stack_node **a, t_stack_node **b)
{
	t_stack_node	*node;

	node = return_cheapest(*b);
	if (node->above_median && node->target_node->above_median)
		rotate_both(a, b, node);
	else if (!node->above_median && !node->target_node->above_median)
		reverse_rotate_both(a, b, node);
	finish_rotation(b, node, 'b');
	finish_rotation(a, node->target_node, 'a');
	pa(a, b, false);
}

void	push_swap(t_stack_node **a, t_stack_node **b)
{
	int	len;

	len = stack_len(*a);
	if (len == 5)
		handle_five(a, b);
	else
		while (len-- > 3)
			pb(b, a, false);
	tiny_sort(a);
	while (*b)
	{
		init_nodes(*a, *b);
		move_nodes(a, b);
	}
	set_current_position(*a);
	finish_rotation(a, find_smallest(*a), 'a');
}
