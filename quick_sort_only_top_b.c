/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_only_top_b.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marsaleh <marsaleh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:29:09 by marsaleh          #+#    #+#             */
/*   Updated: 2026/12/11 15:29:09 by marsaleh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void pa_loop(t_list **a, t_list **b, int loop_i,int flag)
{
	if (flag)
		sb(*b);
	while (loop_i--)
	{
		pa(a, b);
	}
}
static void pa_sb_pa(t_list **a, t_list **b, int loop_t, int flag)
{
	if (flag)
		sb(*b);
	pa(a, b);
	sb(*b);
	while (loop_t)
	{
		pa(a, b);
		loop_t--;
	}
}
static void pa_sb_pa_sa_pa(t_list **a, t_list **b,int flag)
{
	if (flag)
	 sb(*b);
	pa(a,b);
	sb(*b);
	pa(a,b);
	sa(*a);
	pa(a,b);
}
void sort_only_top_b(t_list **a, t_list **b)
{
	int	one;
	int two;
	int three;

	one = (*b)->index;
	two = ((*b)->next)->index;
	three = ((*b)->next->next)->index;
	if (one > two && two > three)
		pa_loop(a, b, 3,0);
	else if (one < two && one > three)
		pa_loop(a, b, 3,1);
	else if (one > three && two < three)
		pa_sb_pa(a, b,2,0);
	else if (one < three && two > three)
		pa_sb_pa(a, b,2,1);
	else if (one > two && one < three)
		pa_sb_pa_sa_pa(a, b,0);
	else
		pa_sb_pa_sa_pa(a, b,1);
}