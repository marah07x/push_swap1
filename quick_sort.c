/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   quick_sort.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: marsaleh <marsaleh@student.42amman.com>   #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/23 09:05:33 by marsaleh         #+#    #+#              */
/*   Updated: 2026/11/27 21:15:18 by marsaleh        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_list *ft_lstpiv(t_list *lst, int size)
{
	t_list *head1;
	t_list *head2;
	int i;
	int n;
	int num_smaller;

	i = 0;
	head2 = lst;
	while (i++ < size)
	{
		n = size;
		num_smaller = 0;
		head1 = lst;
		while (n--)
		{
			if (head1->index < head2->index)
				num_smaller++;
			head1 = head1->next;
		}
		if (num_smaller == (size + 1) / 2)
			return (head2);
		head2 = head2->next;
	}
	return (lst);
}

static int partation_b (t_list **a, t_list **b, t_list *pivot, int num_in_b)
{
	int num_to_a;
	int r;
	r = 0;
	num_to_a = 0;
	while (num_to_a < num_in_b - (num_in_b + 1) / 2)
	{
		if ((*b)->index >= pivot->index)
		{
			pa(a, b);
			num_to_a++;
		}
		else
		{
			rb(b);
			r++;
		}
	}
	fix_rotate_b(b, r,num_in_b - num_to_a);
	return(num_to_a);
}

void sort_the_b_stack(t_list **a, t_list **b, int num_in_b)
{
	t_list *pivot;
	int num_to_a;

	if (num_in_b <= 2 || (num_in_b == 3 && ft_lstsize(*b) == 3))
	{
		sort_small_b(a, b, num_in_b);
		return;
	}
	if (num_in_b == 3)
	{
		sort_only_top_b(a, b);
		return;
	}
	pivot = ft_lstpiv(*b, num_in_b);
	num_to_a = partation_b(a,b,pivot,num_in_b);
	quick_a(a, b, num_to_a);
	sort_the_b_stack(a, b,(num_in_b - num_to_a));
}

static int partition_a (t_list **a, t_list **b, t_list *pivot,int size)	
{
	int r;
	int b_num;

	b_num = 0;
	r = 0;
	while (b_num < (size + 1) / 2)
	{
		if ((*a)->index < pivot->index)
		{
			pb(a, b);
			b_num++;
		}
		else
		{
			ra(a);
			r++;
		}
	}
	fix_rotate_a(a, r,size - b_num);
	return(b_num);
}

void quick_a(t_list **a, t_list **b, int size)
{
	t_list *pivot;
	int b_num;

	if (size <= 2 || is_sorted_n(*a, size) || (size == 3 && ft_lstsize(*a) == 3))
	{
		sort_small_a(a, size);
		return;
	}
	if (size == 3)
	{
		sort_only_top_a(a, b);
		return;
	}
	pivot = ft_lstpiv(*a, size);
	b_num = partition_a(a,b,pivot,size);
	quick_a(a, b, (size - b_num));
	sort_the_b_stack(a, b, b_num);
}
