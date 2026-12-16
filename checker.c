/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balsaray <balsaray@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:35:17 by balsaray          #+#    #+#             */
/*   Updated: 2026/12/16 13:20:07 by balsaray         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	execute_op(char *line, t_list **a, t_list **b)
{
	if (swap_push(line, a, b) == 1)
		return (1);
	if (rotations(line, a, b) == 1)
		return (1);
	return (0);
}

void	checker_error(char *line, t_list **a, t_list **b)
{
	free(line);
	line = get_next_line(0);
	while (line)
	{
		free(line);
		line = get_next_line(0);
	}
	stack_free(a);
	stack_free(b);
	write(2, "Error\n", 6);
	exit(1);
}

void	read_execute(t_list **a, t_list **b)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (execute_op(line, a, b) == 0)
			checker_error(line, a, b);
		free(line);
		line = get_next_line(0);
	}
}

int	main(int argc, char **argv)
{
	t_list	*a;
	t_list	*b;

	a = NULL;
	b = NULL;
	if (argc < 2)
		return (0);
	if (!parser(argc, argv, &a, 1))
	{
		stack_free(&a);
		write(2, "Error\n", 6);
		return (1);
	}
	read_execute(&a, &b);
	if (is_sorted(a) && b == NULL)
	{
		ft_printf("OK\n");
	}
	else
		ft_printf("KO\n");
	stack_free(&a);
	stack_free(&b);
	return (0);
}
