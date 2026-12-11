/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_operations.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marsaleh <marsaleh@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/15 20:12:04 by balsaray          #+#    #+#             */
/*   Updated: 2026/12/11 17:12:37 by marsaleh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(t_list *head)
{
	t_list	*one;
	t_list	*two;
	void	*tempcon;
	int 	tempind;

	if (!head || !head->next)
		return ;
	one = head;
	two = one->next;
	tempcon = one->content;
	tempind = one->index;
	one->content = two->content;
	one->index = two ->index;
	two->content = tempcon;
	two->index = tempind;
}

void	sa(t_list *a)
{
	swap(a);
	ft_printf("sa\n");
	operations_count()[0]++;
}

void	sb(t_list *b)
{
	swap(b);
	ft_printf("sb\n");
	operations_count()[1]++;
}

void	ss(t_list *a, t_list *b)
{
	swap(a);
	swap(b);
	ft_printf("ss\n");
	operations_count()[2]++;
}
