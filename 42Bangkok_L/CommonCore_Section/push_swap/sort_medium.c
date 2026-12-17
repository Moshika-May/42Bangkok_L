/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:10:18 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:10:19 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Width of the window of ranks pushed to b: 1.5 * sqrt(size)
static int	window_width(int size)
{
	int	width;

	width = 1;
	while (width * width * 4 < size * 9)
		width++;
	return (width);
}

// Push the ranks in a sliding window. The smallest ones go to the bottom
// of b, so the big ranks end up close to the top or to the bottom
static void	push_windows(t_ps *ps)
{
	int	width;
	int	rank;

	width = window_width(ps->a.size);
	while (ps->a.size > 0)
	{
		rank = stack_at(&ps->a, 0);
		if (rank > ps->b.size + width)
			do_op(ps, RA);
		else
		{
			do_op(ps, PB);
			if (rank < ps->b.size)
				do_op(ps, RB);
		}
	}
}

// Chunk sort, O(n * sqrt(n))
void	sort_medium(t_ps *ps)
{
	push_windows(ps);
	while (ps->b.size > 0)
	{
		bring_to_top(ps, &ps->b, find_rank(&ps->b, ps->b.size - 1));
		do_op(ps, PA);
	}
}
