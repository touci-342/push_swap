#include "push_swap.h"

void	free_matrix(char **argv)
{
	int	i;

	i = -1;
	if (!argv)
		return ;
	while (argv[i])
		free(argv[i++]);
	free(argv - 1);
}

void	free_stack(t_stack_node **stack)
{
	t_stack_node	*tmp;

	if (!stack)
		return ;
	while (*stack)
	{
		tmp = (*stack)->next;
		free(*stack);
		*stack = tmp;
	}
}

void	error_free(t_stack_node **a, char **argv, bool flag_argc_2)
{
	free_stack(a);
	if (flag_argc_2)
		free_matrix(argv);
	write(2, "Error\n", 6);
	exit(1);
}

int	error_syntax(char *str)
{
	if (*str == '+' || *str == '-')
		str++;
	if (!*str)
		return (1);
	while (*str >= '0' && *str <= '9')
		str++;
	return (*str != '\0');
}

int	error_repetition(t_stack_node *a, int nbr)
{
	while (a)
	{
		if (a->value == nbr)
			return (1);
		a = a->next;
	}
	return (0);
}
