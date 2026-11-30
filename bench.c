/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balsaray <balsaray@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 12:42:29 by balsaray          #+#    #+#             */
/*   Updated: 2026/11/30 15:05:02 by balsaray         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_disorder(double disorder)
{
	int	precent;

	precent = (disorder * 10000) + 0.5;
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd((precent / 100), 2);
	ft_putchar_fd('.', 2);
	if ((precent % 100) < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd((precent % 100), 2);
	ft_putstr_fd("%\n", 2);
}

void	print_operations(void)
{
	int	*operations;

	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(count_total(), 2);
	operations = operations_count();
	ft_putstr_fd("\n[bench] ", 2);
	print_op_count("sa", operations[0]);
	print_op_count("sb", operations[1]);
	print_op_count("ss", operations[2]);
	print_op_count("pa", operations[3]);
	print_op_count("pb", operations[4]);
	ft_putstr_fd("\n[bench] ", 2);
	print_op_count("ra", operations[5]);
	print_op_count("rb", operations[6]);
	print_op_count("rr", operations[7]);
	print_op_count("rra", operations[8]);
	print_op_count("rrb", operations[9]);
	print_op_count("rrr", operations[10]);
	ft_putchar_fd('\n', 2);
}

void	print_strategy(int strategy, int flag)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (strategy == SIMPLE)
		ft_putstr_fd("Simple", 2);
	else if (strategy == MEDIUM)
		ft_putstr_fd("Medium", 2);
	else if (strategy == COMPLEX)
		ft_putstr_fd("Complex", 2);
	else if (strategy == ADAPTIVE)
		ft_putstr_fd("Adaptive", 2);
	ft_putstr_fd(" / ", 2);
	if (flag == SIMPLE)
		ft_putstr_fd("O(n^2)", 2);
	else if (flag == MEDIUM)
		ft_putstr_fd("O(n√n)", 2);
	else if (flag == COMPLEX)
		ft_putstr_fd("O(n log n)", 2);
	ft_putchar_fd('\n', 2);
}

void	print_bench(double disorder, int strategy, int flag)
{
	print_disorder(disorder);
	print_strategy(strategy, flag);
	print_operations();
}
