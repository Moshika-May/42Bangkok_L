/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:09:38 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:09:38 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stacks(t_ps *ps)
{
	free(ps->a.data);
	free(ps->b.data);
	ps->a.data = NULL;
	ps->b.data = NULL;
}

// Put the rank of each number in stack a and measure the disorder.
// Return 0 if there is a duplicate
int	rank_numbers(t_ps *ps, const int *numbers, int size)
{
	int	i;
	int	j;
	int	rank;

	i = 0;
	while (i < size)
	{
		rank = 0;
		j = 0;
		while (j < size)
		{
			if (i != j && numbers[i] == numbers[j])
				return (0);
			if (numbers[j] < numbers[i])
				rank++;
			if (j > i && numbers[j] < numbers[i])
				ps->mistakes++;
			j++;
		}
		ps->a.data[i] = rank;
		i++;
	}
	ps->a.size = size;
	ps->pairs = (long)size * (size - 1) / 2;
	return (1);
}

// Fill stack a with the arguments. Return 0 on error, with nothing to free
int	init_stacks(t_ps *ps, int count, char **args)
{
	int	*numbers;
	int	size;
	int	valid;

	size = count_numbers(count, args);
	if (size == 0)
		return (0);
	numbers = malloc(sizeof(int) * size);
	ps->a.data = malloc(sizeof(int) * size);
	ps->b.data = malloc(sizeof(int) * size);
	ps->a.capacity = size;
	ps->b.capacity = size;
	valid = (numbers && ps->a.data && ps->b.data && parse_numbers(count, args,
				numbers) && rank_numbers(ps, numbers, size));
	free(numbers);
	if (!valid)
		free_stacks(ps);
	return (valid);
}
