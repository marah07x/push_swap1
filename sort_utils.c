/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balsaray <balsaray@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 12:36:47 by marsaleh          #+#    #+#             */
/*   Updated: 2026/12/12 16:39:16 by balsaray         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_list *a)
{
	while (a && a->next)
	{
		if (*(int *)a->content > *(int *)a->next->content)
			return (0);
		a = a->next;
	}
	return (1);
}

void	sort_2nodes(t_list **a)
{
	if (!a || !*a || !(*a)->next)
		return ;
	if (*(int *)(*a)->content > *(int *)(*a)->next->content)
		sa(*a);
}

void	sort_3nodes(t_list **a)
{
	int	node_one;
	int	node_two;
	int	node_three;

	node_one = *(int *)(*a)->content;
	node_two = *(int *)(*a)->next->content;
	node_three = *(int *)(*a)->next->next->content;
	if (node_one > node_two && node_one > node_three)
		ra(a);
	else if (node_two > node_one && node_two > node_three)
		rra(a);
	sort_2nodes(a);
}
