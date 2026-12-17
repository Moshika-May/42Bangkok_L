/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:09:44 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:09:44 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// Return 1 if the argument is an option
static int	parse_option(t_ps *ps, const char *arg)
{
	if (ft_strncmp(arg, "--bench", 8) == 0)
		ps->bench = 1;
	else if (ft_strncmp(arg, "--simple", 9) == 0)
		ps->strategy = SIMPLE;
	else if (ft_strncmp(arg, "--medium", 9) == 0)
		ps->strategy = MEDIUM;
	else if (ft_strncmp(arg, "--complex", 10) == 0)
		ps->strategy = COMPLEX;
	else if (ft_strncmp(arg, "--adaptive", 11) == 0)
		ps->strategy = ADAPTIVE;
	else
		return (0);
	return (1);
}

int	main(int argc, char **argv)
{
	t_ps	ps;
	int		i;

	ps = (t_ps){0};
	i = 1;
	while (i < argc && parse_option(&ps, argv[i]))
		i++;
	if (i >= argc)
		return (0);
	if (!init_stacks(&ps, argc - i, argv + i))
	{
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	sort_stacks(&ps);
	if (ps.bench)
		print_bench(&ps);
	free_stacks(&ps);
	return (0);
}
