/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:10:02 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:10:02 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"
# include <stdlib.h>
# include <unistd.h>

# define OP_COUNT 11

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR
}				t_op;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}				t_strategy;

// Circular buffer: moving the head makes a rotation cost O(1)
typedef struct s_stack
{
	int			*data;
	int			capacity;
	int			head;
	int			size;
}				t_stack;

// The stacks hold ranks (0 is the smallest number), not the numbers
typedef struct s_ps
{
	t_stack		a;
	t_stack		b;
	t_strategy	strategy;
	t_strategy	regime;
	int			bench;
	long		mistakes;
	long		pairs;
	int			counts[OP_COUNT];
}				t_ps;

// Where a chunk of consecutive ranks is stored
typedef enum e_place
{
	TOP_A,
	BOTTOM_A,
	TOP_B,
	BOTTOM_B
}				t_place;

typedef struct s_chunk
{
	t_place		place;
	int			min;
	int			size;
}				t_chunk;

int				stack_at(const t_stack *stack, int index);
void			stack_swap(t_stack *stack);
void			stack_push(t_stack *from, t_stack *to);
void			stack_rotate(t_stack *stack);
void			stack_reverse_rotate(t_stack *stack);

char			*op_name(t_op op);
void			apply_op(t_ps *ps, t_op op);
void			do_op(t_ps *ps, t_op op);
void			bring_to_top(t_ps *ps, t_stack *stack, int index);

int				init_stacks(t_ps *ps, int count, char **args);
void			free_stacks(t_ps *ps);
int				count_numbers(int count, char **args);
int				parse_numbers(int count, char **args, int *numbers);
int				rank_numbers(t_ps *ps, const int *numbers, int size);

int				is_sorted(const t_stack *stack);
int				find_rank(const t_stack *stack, int rank);
void			sort_simple(t_ps *ps);
void			sort_medium(t_ps *ps);
void			sort_chunk(t_ps *ps, t_chunk chunk);
void			sort_three(t_ps *ps);
void			sort_three_top(t_ps *ps, int max);
void			sort_stacks(t_ps *ps);

void			print_bench(const t_ps *ps);

#endif
