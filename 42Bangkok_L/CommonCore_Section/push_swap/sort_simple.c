/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:10:23 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:10:23 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Tell if rotating the stack is enough to sort it
static int	is_rotated(const t_stack *stack)
{
	int	drops;
	int	i;

	drops = 0;
	i = 0;
	while (i < stack->size)
	{
		if (stack_at(stack, i) > stack_at(stack, (i + 1) % stack->size))
			drops++;
		i++;
	}
	return (drops <= 1);
}

// Selection sort, O(n^2): push the minimum to b until a is sorted, then
// push everything back
void	sort_simple(t_ps *ps)
{
	int	min;
	int	index;

	min = 0;
	while (!is_rotated(&ps->a) && ps->a.size > 3)
	{
		index = find_rank(&ps->a, min);
		if (index == 1)
			do_op(ps, SA);
		else
			bring_to_top(ps, &ps->a, index);
		if (is_sorted(&ps->a))
			break ;
		do_op(ps, PB);
		min++;
	}
	if (is_rotated(&ps->a))
		bring_to_top(ps, &ps->a, find_rank(&ps->a, min));
	else
		sort_three(ps);
	while (ps->b.size > 0)
		do_op(ps, PA);
}
