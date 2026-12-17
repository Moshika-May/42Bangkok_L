/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:10:14 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:10:14 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Move the next number of a chunk to another place
static void	move_number(t_ps *ps, t_place from, t_place to)
{
	if (from == BOTTOM_A)
		do_op(ps, RRA);
	if (from == BOTTOM_B)
		do_op(ps, RRB);
	if ((from == TOP_A || from == BOTTOM_A) && (to == TOP_B || to == BOTTOM_B))
		do_op(ps, PB);
	if ((from == TOP_B || from == BOTTOM_B) && (to == TOP_A || to == BOTTOM_A))
		do_op(ps, PA);
	if (to == BOTTOM_A)
		do_op(ps, RA);
	if (to == BOTTOM_B)
		do_op(ps, RB);
}

static int	next_rank(const t_ps *ps, t_place place)
{
	if (place == TOP_A)
		return (stack_at(&ps->a, 0));
	if (place == BOTTOM_A)
		return (stack_at(&ps->a, ps->a.size - 1));
	if (place == TOP_B)
		return (stack_at(&ps->b, 0));
	return (stack_at(&ps->b, ps->b.size - 1));
}

// Split a chunk in three: parts[0] gets the smallest ranks, parts[2] the
// biggest ones. Each part goes to a different place
static void	split_chunk(t_ps *ps, t_chunk chunk, t_chunk parts[3])
{
	int	i;
	int	rank;

	parts[0] = (t_chunk){BOTTOM_B, chunk.min, chunk.size / 3};
	parts[1] = (t_chunk){BOTTOM_A, chunk.min + chunk.size / 3, chunk.size / 3};
	parts[2] = (t_chunk){TOP_A, chunk.min + chunk.size / 3 * 2, chunk.size
		- chunk.size / 3 * 2};
	if (chunk.place == BOTTOM_B)
		parts[0].place = TOP_B;
	if (chunk.place == TOP_A || chunk.place == BOTTOM_A)
		parts[1].place = TOP_B;
	if (chunk.place == TOP_A)
		parts[2].place = BOTTOM_A;
	i = 0;
	while (i++ < chunk.size)
	{
		rank = next_rank(ps, chunk.place);
		if (rank >= parts[2].min)
			move_number(ps, chunk.place, parts[2].place);
		else if (rank >= parts[1].min)
			move_number(ps, chunk.place, parts[1].place);
		else
			move_number(ps, chunk.place, parts[0].place);
	}
}

// Put a chunk of 1 to 3 ranks at the top of a, then sort it there
static void	sort_small_chunk(t_ps *ps, t_chunk chunk)
{
	int	i;

	i = 0;
	while (i++ < chunk.size && chunk.place != TOP_A)
		move_number(ps, chunk.place, TOP_A);
	if (chunk.size == 3)
		sort_three_top(ps, chunk.min + 2);
	else if (chunk.size == 2 && stack_at(&ps->a, 0) > stack_at(&ps->a, 1))
		do_op(ps, SA);
}

// Quick sort with three parts, O(n * log(n)).
// Every bigger rank is already sorted at the top of a: put the chunk
// above them, starting with its biggest part
void	sort_chunk(t_ps *ps, t_chunk chunk)
{
	t_chunk	parts[3];

	if (chunk.place == BOTTOM_A && chunk.size == ps->a.size)
		chunk.place = TOP_A;
	if (chunk.place == BOTTOM_B && chunk.size == ps->b.size)
		chunk.place = TOP_B;
	if (chunk.size > 3 || (chunk.size == 3 && chunk.place == BOTTOM_B))
	{
		split_chunk(ps, chunk, parts);
		sort_chunk(ps, parts[2]);
		sort_chunk(ps, parts[1]);
		sort_chunk(ps, parts[0]);
	}
	else
		sort_small_chunk(ps, chunk);
}
