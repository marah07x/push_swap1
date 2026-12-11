/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_only_top_a.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marsaleh <marsaleh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:32:55 by marsaleh          #+#    #+#             */
/*   Updated: 2026/12/11 15:32:55 by marsaleh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
static void pb_sa_pa_combo(t_list **a, t_list **b)
{
	pb(a, b);
	sa(*a);
	pa(a, b);
}
static void sa_pb_sa_pa_combo(t_list **a,t_list **b)
{
	sa(*a);
	pb(a,b);
	sa(*a);
	pa(a,b);

}
void sort_only_top_a(t_list **a, t_list **b)
{
	int one;
	int two;
	int three;

	one = (*a)->index;
	two = ((*a)->next)->index;
	three = ((*a)->next->next)->index;
	if (one < two && two < three)
		return;
	else if (one > two && one < three)
		sa(*a);
	else if (one < three && three < two)
		pb_sa_pa_combo(a, b);
	else if (one > three && two < three)
		sa_pb_sa_pa_combo(a, b);
	else if (one > three && two > one)
	{
		pb_sa_pa_combo(a, b);
		sa(*a);
	}
	else
	{
		sa_pb_sa_pa_combo(a, b);
		sa(*a);
	}
}