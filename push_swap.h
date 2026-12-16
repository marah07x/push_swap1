/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balsaray <balsaray@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 11:24:19 by marsaleh          #+#    #+#             */
/*   Updated: 2026/12/16 13:26:32 by balsaray         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "get_next_line/get_next_line.h"
# include "printf/ft_printf.h"
# include <limits.h>

# define SIMPLE 1
# define MEDIUM 2
# define COMPLEX 3
# define ADAPTIVE 4
# define BENCH 5

int		is_duplicate(t_list *a, int value);
int		parser(int argc, char **argv, t_list **a, int start);

void	stack_free(t_list **lst);

t_list	*lst_pop(t_list **lst);
t_list	*lst_pop_last(t_list **lst);
int		is_num(char *input);

int		to_num(char *s, int *res);
void	swap(t_list *head);
void	sa(t_list *a);
void	sb(t_list *b);
void	ss(t_list *a, t_list *b);
void	push(t_list **src, t_list **dst);
void	pa(t_list **a, t_list **b);
void	pb(t_list **a, t_list **b);
void	rotate(t_list **head);
void	ra(t_list **a);
void	rb(t_list **b);
void	rr(t_list **a, t_list **b);
void	reverse(t_list **head);
void	rra(t_list **a);
void	rrb(t_list **b);
void	rrr(t_list **a, t_list **b);
double	compute_disorder(t_list *a);
int		*operations_count(void);
t_list	*selction_sort(t_list **a, t_list **b);
void	print_op_count(char *operation, int count);
void	chunk_based(t_list **a, t_list **b);
void	rank_list(t_list *a);
int		is_sorted(t_list *a);
int		read_flag(int argc, char **argv, int *strategy, int *bench);
void	select_strategy(int strategy, t_list **a, t_list **b);
void	sort_small_b(t_list **a, t_list **b, int size);
void	sort_the_b_stack(t_list **a, t_list **b, int num_in_b);
void	quick_a(t_list **a, t_list **b, int size);
void	sort_only_top_a(t_list **a, t_list **b);
void	sort_only_top_b(t_list **a, t_list **b);
void	sort_small_b(t_list **a, t_list **b, int size);
void	sort_small_a(t_list **a, int size);
void	fix_rotate_b(t_list **b, int num_rotated, int size);
void	fix_rotate_a(t_list **a, int num_rotated, int size);
int		is_sorted_n(t_list *lst, int n);
void	sort_2nodes(t_list **a);
void	sort_3nodes(t_list **a);
int		count_total(void);
void	print_bench(double disorder, int strategy, int flag);
int		adaptive_flags(int strategy, double disorder);
int		get_min(t_list *a);
int		find_target(t_list *a, int rank);
int		findmax(int a, int b);
int		calc_cost(int a_pos, int size_a, int b_pos, int size_b);
int		find_cheapest(t_list *a, t_list *b, int size_a, int size_b);
void	rotate_up(t_list **a, t_list **b, int a_rotate, int b_rotate);
void	rotate_down(t_list **a, t_list **b, int a_rotate, int b_rotate);
void	do_cheapest(t_list **a, t_list **b, int rank);
void	insertion_sort(t_list **a, t_list **b);
int	swap_push(char *line, t_list **a, t_list **b);
int	rotations(char *line, t_list **a, t_list **b);
#endif
