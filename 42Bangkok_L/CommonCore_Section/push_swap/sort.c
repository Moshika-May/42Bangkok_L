/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:10:08 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:10:08 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(const t_stack *stack)
{
	int	i;

	i = 1;
	while (i < stack->size)
	{
		if (stack_at(stack, i - 1) > stack_at(stack, i))
			return (0);
		i++;
	}
	return (1);
}

// The rank must be in the stack
int	find_rank(const t_stack *stack, int rank)
{
	int	i;

	i = 0;
	while (stack_at(stack, i) != rank)
		i++;
	return (i);
}

// Choose the complexity class: the disorder decides for the adaptive
// strategy. The thresholds are 0.2 and 0.5
static t_strategy	choose_regime(const t_ps *ps)
{
	if (ps->strategy != ADAPTIVE)
		return (ps->strategy);
	if (ps->mistakes * 5 < ps->pairs || ps->pairs == 0)
		return (SIMPLE);
	if (ps->mistakes * 2 < ps->pairs)
		return (MEDIUM);
	return (COMPLEX);
}

void	sort_stacks(t_ps *ps)
{
	ps->regime = choose_regime(ps);
	if (is_sorted(&ps->a))
		return ;
	if (ps->regime == SIMPLE || (ps->strategy == ADAPTIVE && ps->a.size <= 5))
		sort_simple(ps);
	else if (ps->regime == MEDIUM)
		sort_medium(ps);
	else
		sort_chunk(ps, (t_chunk){TOP_A, 0, ps->a.size});
}
