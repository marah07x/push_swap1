/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_sort_small_a.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marsaleh <marsaleh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:47:23 by marsaleh          #+#    #+#             */
/*   Updated: 2026/12/11 15:47:23 by marsaleh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

int is_sorted_n(t_list *lst, int n)
{
	while (n-- > 1)
	{
		if (lst->index > (lst->next)->index)
			return (0);
		lst = lst->next;
	}
	return (1);
}
static void sort_3nodes_acen(t_list **a)
{
	int one;
	int two;
	int three;

	one = (*a)->index;
	two = ((*a)->next)->index;
	three = ((*a)->next->next)->index;
	if (one > two && two > three)
	{
		sa(*a);
		rra(a);
	}
	else if (one > two && two < three && one > three)
		ra(a);
	else if (one < two && two > three && one < three)
	{
		sa(*a);
		ra(a);
	}
	else if (one > two && two <three && one < three)
		sa(*a);
	else if (one < two && two > three && one > three)
		rra(a);
}
void sort_small_a(t_list **a, int size)
{
	if (size <= 1 || is_sorted_n(*a, size))
		return;
	if (size == 2 && (*a)->next && (*a)->index > ((*a)->next)->index)
	{
		sort_2nodes(a);
		return;
	}
	else if (size == 3)
	{
		sort_3nodes_acen(a);
		return;
	}
}