/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balsaray <balsaray@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 17:25:19 by balsaray          #+#    #+#             */
/*   Updated: 2026/12/12 17:27:33 by balsaray         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_min(t_list *a)
{
	int	i;
	int	min_pos;
	int	min_index;

	i = 0;
	min_pos = 0;
	min_index = INT_MAX;
	while (a)
	{
		if (a->index < min_index)
		{
			min_index = a->index;
			min_pos = i;
		}
		a = a->next;
		i++;
	}
	return (min_pos);
}

int	find_target(t_list *a, int rank)
{
	int		i;
	int		target_pos;
	int		target_index;
	t_list	*temp;

	temp = a;
	i = 0;
	target_pos = 0;
	target_index = INT_MAX;
	while (temp)
	{
		if (temp->index > rank && temp->index < target_index)
		{
			target_index = temp->index;
			target_pos = i;
		}
		temp = temp->next;
		i++;
	}
	if (target_index == INT_MAX)
		return (get_min(a));
	return (target_pos);
}

int	findmax(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}

int	calc_cost(int a_pos, int size_a, int b_pos, int size_b)
{
	int	cost[4];
	int	i;
	int	min;

	i = 1;
	cost[0] = findmax(a_pos, b_pos);
	cost[1] = findmax(size_a - a_pos, size_b - b_pos);
	cost[2] = a_pos + (size_b - b_pos);
	cost[3] = (size_a - a_pos) + b_pos;
	min = cost[0];
	while (i < 4)
	{
		if (cost[i] < min)
			min = cost[i];
		i++;
	}
	return (min);
}

int	find_cheapest(t_list *a, t_list *b, int size_a, int size_b)
{
	t_list	*temp;
	int		i;
	int		best_cost;
	int		best_rank;
	int		cost;

	temp = b;
	i = 0;
	best_cost = INT_MAX;
	best_rank = 0;
	while (temp)
	{
		cost = calc_cost(find_target(a, temp->index), size_a, i, size_b);
		if (cost < best_cost)
		{
			best_cost = cost;
			best_rank = temp->index;
		}
		temp = temp->next;
		i++;
	}
	return (best_rank);
}
