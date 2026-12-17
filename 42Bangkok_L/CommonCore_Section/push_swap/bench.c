/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:09:19 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:09:19 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Display the disorder as a percentage with two decimals, rounded
static void	print_disorder(const t_ps *ps)
{
	int	hundredths;

	hundredths = 0;
	if (ps->pairs > 0)
		hundredths = (int)((ps->mistakes * 10000 + ps->pairs / 2) / ps->pairs);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(hundredths / 100, 2);
	ft_putstr_fd(".", 2);
	ft_putnbr_fd(hundredths / 10 % 10, 2);
	ft_putnbr_fd(hundredths % 10, 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(const t_ps *ps)
{
	static char	*names[4] = {"Adaptive", "Simple", "Medium", "Complex"};
	static char	*classes[4] = {"", "O(n²)", "O(n√n)", "O(n log n)"};

	ft_putstr_fd("[bench] strategy: ", 2);
	ft_putstr_fd(names[ps->strategy], 2);
	ft_putstr_fd(" / ", 2);
	ft_putstr_fd(classes[ps->regime], 2);
	ft_putstr_fd("\n", 2);
}

static void	print_counts(const t_ps *ps, int first, int last)
{
	ft_putstr_fd("[bench]", 2);
	while (first <= last)
	{
		ft_putstr_fd(" ", 2);
		ft_putstr_fd(op_name(first), 2);
		ft_putstr_fd(": ", 2);
		ft_putnbr_fd(ps->counts[first], 2);
		first++;
	}
	ft_putstr_fd("\n", 2);
}

void	print_bench(const t_ps *ps)
{
	int	total;
	int	i;

	total = 0;
	i = 0;
	while (i < OP_COUNT)
		total += ps->counts[i++];
	print_disorder(ps);
	print_strategy(ps);
	ft_putstr_fd("[bench] total_ops: ", 2);
	ft_putnbr_fd(total, 2);
	ft_putstr_fd("\n", 2);
	print_counts(ps, SA, PB);
	print_counts(ps, RA, RRR);
}
