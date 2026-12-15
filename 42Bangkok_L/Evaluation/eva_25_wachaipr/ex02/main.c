/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_tail.h"

void	ft_print_header(char *file, int *printed)
{
	if (*printed)
		write(1, "\n", 1);
	write(1, "==> ", 4);
	ft_putstr_fd(1, file);
	write(1, " <==\n", 5);
	*printed = 1;
}

int	ft_tail_file(char *file, t_tail *t)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
	{
		ft_print_open_error(t->prog, file, strerror(errno));
		return (1);
	}
	if (t->file_cnt > 1)
		ft_print_header(file, &t->printed);
	if (ft_tail_fd(fd, t->count) == -1)
	{
		ft_print_read_error(t->prog, file, strerror(errno));
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

int	ft_process_tail(char **files, t_tail *t)
{
	int	i;
	int	exit_status;

	i = -1;
	exit_status = 0;
	while (files[++i])
	{
		if (ft_tail_file(files[i], t))
			exit_status = 1;
	}
	return (exit_status);
}

int	main(int argc, char **argv)
{
	t_tail	t;
	char	*files[1000];

	(void)argc;
	t.printed = 0;
	if (!parse_args(argv, &t.count, files, &t.file_cnt))
		return (1);
	if (t.count == -1)
		return (1);
	if (t.file_cnt == 0)
	{
		if (ft_tail_fd(0, t.count) == -1)
			return (1);
		return (0);
	}
	t.prog = argv[0];
	return (ft_process_tail(files, &t));
}
