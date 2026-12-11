/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_sort_small_b.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marsaleh <marsaleh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:49:54 by marsaleh          #+#    #+#             */
/*   Updated: 2026/12/11 15:49:54 by marsaleh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int is_sorted_desc_n(t_list *lst, int n)
{
	while (n > 1)
	{
		if (lst->index < lst->next->index)
			return (0);
		lst = lst->next;
		n--;
	}
	return (1);
}

static void sort_3nodes_desc(t_list **b)
{
	int one;
	int two;
	int three;

	one = (*b)->index;
	two = ((*b)->next)->index;
	three = ((*b)->next->next)->index;
	if (one < two && two < three)
	{
		sb(*b);
		rrb(b);
	}
	else if (one < two && two > three && one < three)
		rb(b);
	else if (one > two && two < three && one < three)
		rrb(b);
	else if (one < two && two > three && one > three)
		sb(*b);
	else if (one > two && two < three && one > three)
	{
		sb(*b);
		rb(b);
	}

}
static void sort_2nodes_desc(t_list **b)
{
	if (!b || !*b || !(*b)->next)
		return;
	if ((*b)->index < (*b)->next->index)
		sb(*b);
}
void sort_small_b(t_list **a, t_list **b, int size)
{
	if (size < 1)
		return;
	if (!is_sorted_desc_n(*b, size))
	{
		if (size == 2)
			sort_2nodes_desc(b);
		else if (size == 3)
			sort_3nodes_desc(b);
	}
	while (size--)
		pa(a, b);
}