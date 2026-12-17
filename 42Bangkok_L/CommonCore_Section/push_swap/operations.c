/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:09:49 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:09:50 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	*op_name(t_op op)
{
	static char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb",
		"ra", "rb", "rr", "rra", "rrb", "rrr"};

	return (names[op]);
}

void	apply_op(t_ps *ps, t_op op)
{
	if (op == SA || op == SS)
		stack_swap(&ps->a);
	if (op == SB || op == SS)
		stack_swap(&ps->b);
	if (op == PA)
		stack_push(&ps->b, &ps->a);
	if (op == PB)
		stack_push(&ps->a, &ps->b);
	if (op == RA || op == RR)
		stack_rotate(&ps->a);
	if (op == RB || op == RR)
		stack_rotate(&ps->b);
	if (op == RRA || op == RRR)
		stack_reverse_rotate(&ps->a);
	if (op == RRB || op == RRR)
		stack_reverse_rotate(&ps->b);
}

// Apply the operation, count it for the benchmark and display it
void	do_op(t_ps *ps, t_op op)
{
	apply_op(ps, op);
	ps->counts[op]++;
	ft_putstr_fd(op_name(op), 1);
	ft_putstr_fd("\n", 1);
}

// Rotate a stack in the shortest direction until index is at the top
void	bring_to_top(t_ps *ps, t_stack *stack, int index)
{
	t_op	rotate;
	t_op	reverse;

	rotate = RA;
	reverse = RRA;
	if (stack == &ps->b)
	{
		rotate = RB;
		reverse = RRB;
	}
	if (index <= stack->size / 2)
	{
		while (index-- > 0)
			do_op(ps, rotate);
		return ;
	}
	index = stack->size - index;
	while (index-- > 0)
		do_op(ps, reverse);
}
