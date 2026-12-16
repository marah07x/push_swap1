/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balsaray <balsaray@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 13:20:17 by balsaray          #+#    #+#             */
/*   Updated: 2026/12/16 13:28:41 by balsaray         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	swap_push(char *line, t_list **a, t_list **b)
{
	if (ft_strncmp(line, "sa\n", 4) == 0)
		swap(*a);
	else if (ft_strncmp(line, "sb\n", 4) == 0)
		swap(*b);
	else if (ft_strncmp(line, "ss\n", 4) == 0)
	{
		swap(*a);
		swap(*b);
	}
	else if (ft_strncmp(line, "pa\n", 4) == 0)
		push(b, a);
	else if (ft_strncmp(line, "pb\n", 4) == 0)
		push(a, b);
	else
		return (0);
	return (1);
}

int	rotations(char *line, t_list **a, t_list **b)
{
	if (ft_strncmp(line, "ra\n", 4) == 0)
		rotate(a);
	else if (ft_strncmp(line, "rb\n", 4) == 0)
		rotate(b);
	else if (ft_strncmp(line, "rr\n", 4) == 0)
	{
		rotate(a);
		rotate(b);
	}
	else if (ft_strncmp(line, "rra\n", 5) == 0)
		reverse(a);
	else if (ft_strncmp(line, "rrb\n", 5) == 0)
		reverse(b);
	else if (ft_strncmp(line, "rrr\n", 5) == 0)
	{
		reverse(a);
		reverse(b);
	}
	else
		return (0);
	return (1);
}
