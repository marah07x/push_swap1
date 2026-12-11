/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quick_sort_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marsaleh <marsaleh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 13:24:49 by marsaleh          #+#    #+#             */
/*   Updated: 2026/12/11 13:24:49 by marsaleh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void fix_rotate_b(t_list **b, int num_rotated, int size)
{
	int len;

	if (!b || !*b || num_rotated <= 0)
			return;
	if (ft_lstsize(*b) != (unsigned int) size)
	{
		len = ft_lstsize(*b);
		if (num_rotated > len / 2)
		{
			while (num_rotated++ < len)
			{
				rb(b);
			}
		}
		else
		{
			while (num_rotated--)
			{
				rrb(b);
			}
		}
	}
	return ;
}
void fix_rotate_a(t_list **a, int num_rotated, int size)
{
	int len;

	if (!a || !*a || num_rotated < 0)
		return;
	if (ft_lstsize(*a) != (unsigned int)size)
	{
		len = ft_lstsize(*a);
		if (num_rotated > len / 2)
		{
			while (num_rotated++ < len)
			{
				ra(a);
			}
		}
		else
		{
			while (num_rotated--)
			{
				rra(a);
			}
		}
	}
}