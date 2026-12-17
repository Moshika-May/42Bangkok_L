/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:10:28 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:10:28 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Sort the 3 numbers left in stack a, in at most 2 operations
void	sort_three(t_ps *ps)
{
	int	first;
	int	second;
	int	third;

	first = stack_at(&ps->a, 0);
	second = stack_at(&ps->a, 1);
	third = stack_at(&ps->a, 2);
	if (first > second && first > third)
		do_op(ps, RA);
	else if (second > first && second > third)
		do_op(ps, RRA);
	if (stack_at(&ps->a, 0) > stack_at(&ps->a, 1))
		do_op(ps, SA);
}

// Same with a chunk of 3 ranks that has bigger ranks under it
void	sort_three_top(t_ps *ps, int max)
{
	if (ps->a.size == 3)
	{
		sort_three(ps);
		return ;
	}
	if (stack_at(&ps->a, 0) == max)
		do_op(ps, SA);
	if (stack_at(&ps->a, 1) == max)
	{
		do_op(ps, RA);
		do_op(ps, SA);
		do_op(ps, RRA);
	}
	if (stack_at(&ps->a, 0) > stack_at(&ps->a, 1))
		do_op(ps, SA);
}
