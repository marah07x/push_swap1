/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marsaleh <marsaleh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 14:43:43 by marsaleh          #+#    #+#             */
/*   Updated: 2026/11/30 14:17:57 by balsaray         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	input_val(int argc, char **argv, t_list **a, int *flags)
{
	int	start;

	start = read_flag(argc, argv, &flags[0], &flags[1]);
	if (start == -1)
	{
		write(2, "Error\n", 6);
		return (-1);
	}
	if (start == argc)
		return (0);
	if (!parser(argc, argv, a, start))
	{
		stack_free(a);
		write(2, "Error\n", 6);
		return (-1);
	}
	return (1);
}

void	sorting(t_list **a, t_list **b, int *flags)
{
	double	disorder;
	int		adaptive_strategy;

	disorder = compute_disorder(*a);
	adaptive_strategy = adaptive_flags(flags[0], disorder);
	if (!is_sorted(*a))
	{
		rank_list(*a);
		select_strategy(adaptive_strategy, a, b);
	}
	if (flags[1] == 1)
	{
		print_bench(disorder, flags[0], adaptive_strategy);
	}
}

int	main(int argc, char **argv)
{
	t_list	*a;
	t_list	*b;
	int		flags[2];
	int		valid;

	a = NULL;
	b = NULL;
	if (argc < 2)
		return (0);
	flags[0] = 0;
	flags[1] = 0;
	valid = input_val(argc, argv, &a, flags);
	if (valid == -1)
		return (1);
	if (valid == 0)
		return (0);
	sorting(&a, &b, flags);
	stack_free(&a);
	stack_free(&b);
	return (0);
}
