/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 13:09:26 by cninyawe          #+#    #+#             */
/*   Updated: 2026/12/17 13:09:27 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

// Read a line without its newline. Return 1 if there is a line, 0 at the
// end of the input and -1 if the line is too long or not finished
static int	read_line(char line[LINE_SIZE])
{
	int		length;
	ssize_t	bytes_read;
	char	c;

	length = 0;
	bytes_read = read(0, &c, 1);
	while (bytes_read == 1 && c != '\n' && length < LINE_SIZE - 1)
	{
		line[length++] = c;
		bytes_read = read(0, &c, 1);
	}
	line[length] = '\0';
	if (bytes_read == 0 && length == 0)
		return (0);
	if (bytes_read != 1 || c != '\n')
		return (-1);
	return (1);
}

// Return 0 if the operation does not exist
static int	run_line(t_ps *ps, const char *line)
{
	int	op;

	op = 0;
	while (op < OP_COUNT)
	{
		if (ft_strncmp(line, op_name(op), LINE_SIZE) == 0)
		{
			apply_op(ps, op);
			return (1);
		}
		op++;
	}
	return (0);
}

// Nothing is displayed before the end, so the operations can be executed
// while they are read. Return 0 on error
static int	run_operations(t_ps *ps)
{
	char	line[LINE_SIZE];
	int		status;

	status = read_line(line);
	while (status == 1)
	{
		if (!run_line(ps, line))
			return (0);
		status = read_line(line);
	}
	return (status == 0);
}

int	main(int argc, char **argv)
{
	t_ps	ps;
	int		valid;

	if (argc < 2)
		return (0);
	ps = (t_ps){0};
	valid = init_stacks(&ps, argc - 1, argv + 1);
	if (valid)
		valid = run_operations(&ps);
	if (!valid)
		ft_putstr_fd("Error\n", 2);
	else if (is_sorted(&ps.a) && ps.b.size == 0)
		ft_putstr_fd("OK\n", 1);
	else
		ft_putstr_fd("KO\n", 1);
	free_stacks(&ps);
	return (!valid);
}
