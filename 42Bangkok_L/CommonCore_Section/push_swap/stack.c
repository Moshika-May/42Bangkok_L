/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:10:34 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:10:34 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Index 0 is the top of the stack
int	stack_at(const t_stack *stack, int index)
{
	return (stack->data[(stack->head + index) % stack->capacity]);
}

void	stack_swap(t_stack *stack)
{
	int	second;
	int	top;

	if (stack->size < 2)
		return ;
	second = (stack->head + 1) % stack->capacity;
	top = stack->data[stack->head];
	stack->data[stack->head] = stack->data[second];
	stack->data[second] = top;
}

void	stack_push(t_stack *from, t_stack *to)
{
	if (from->size == 0)
		return ;
	to->head = (to->head + to->capacity - 1) % to->capacity;
	to->data[to->head] = from->data[from->head];
	to->size++;
	from->head = (from->head + 1) % from->capacity;
	from->size--;
}

void	stack_rotate(t_stack *stack)
{
	int	top;

	if (stack->size < 2)
		return ;
	top = stack->data[stack->head];
	stack->head = (stack->head + 1) % stack->capacity;
	stack->data[(stack->head + stack->size - 1) % stack->capacity] = top;
}

void	stack_reverse_rotate(t_stack *stack)
{
	int	last;

	if (stack->size < 2)
		return ;
	last = stack_at(stack, stack->size - 1);
	stack->head = (stack->head + stack->capacity - 1) % stack->capacity;
	stack->data[stack->head] = last;
}
