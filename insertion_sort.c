/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balsaray <balsaray@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:19:37 by balsaray          #+#    #+#             */
/*   Updated: 2026/12/16 13:24:30 by balsaray         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate_up(t_list **a, t_list **b, int a_rotate, int b_rotate)
{
	while (a_rotate > 0 && b_rotate > 0)
	{
		rr(a, b);
		a_rotate--;
		b_rotate--;
	}
	while (a_rotate > 0)
	{
		ra(a);
		a_rotate--;
	}
	while (b_rotate > 0)
	{
		rb(b);
		b_rotate--;
	}
}

void	rotate_down(t_list **a, t_list **b, int a_rotate, int b_rotate)
{
	while (a_rotate > 0 && b_rotate > 0)
	{
		rrr(a, b);
		a_rotate--;
		b_rotate--;
	}
	while (a_rotate > 0)
	{
		rra(a);
		a_rotate--;
	}
	while (b_rotate > 0)
	{
		rrb(b);
		b_rotate--;
	}
}

void	do_cheapest(t_list **a, t_list **b, int rank)
{
	int	a_pos;
	int	b_pos;
	int	size_a;
	int	size_b;
	int	cost;

	size_a = ft_lstsize(*a);
	size_b = ft_lstsize(*b);
	a_pos = find_target(*a, rank);
	b_pos = find_target(*b, rank - 1);
	cost = calc_cost(a_pos, size_a, b_pos, size_b);
	if (findmax(a_pos, b_pos) == cost)
		rotate_up(a, b, a_pos, b_pos);
	else if (findmax(size_a - a_pos, size_b - b_pos) == cost)
		rotate_down(a, b, size_a - a_pos, size_b - b_pos);
	else if ((a_pos + (size_b - b_pos)) == cost)
	{
		rotate_up(a, b, a_pos, 0);
		rotate_down(a, b, 0, size_b - b_pos);
	}
	else
	{
		rotate_down(a, b, size_a - a_pos, 0);
		rotate_up(a, b, 0, b_pos);
	}
}

void	min_to_top(t_list **a)
{
	int	pos;
	int	size;

	pos = get_min(*a);
	size = ft_lstsize(*a);
	while (pos > 0 && pos <= size / 2)
	{
		ra(a);
		pos--;
	}
	while (pos > size / 2 && pos < size)
	{
		rra(a);
		pos++;
	}
}

void	insertion_sort(t_list **a, t_list **b)
{
	while (ft_lstsize(*a) > 3)
	{
		pb(a, b);
	}
	sort_3nodes(a);
	while (*b)
	{
		do_cheapest(a, b, find_cheapest(*a, *b, ft_lstsize(*a),
				ft_lstsize(*b)));
		pa(a, b);
	}
	min_to_top(a);
}
