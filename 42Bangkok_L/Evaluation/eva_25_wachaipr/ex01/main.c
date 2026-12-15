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

#include "ft_cat.h"

void	ft_cat_file(char *prog, char *file, int *exit_status)
{
	int	fd;
	int	err;

	if (file[0] == '-' && file[1] == '\0')
	{
		if (ft_cat_fd(0, prog, NULL) == -1)
			*exit_status = 1;
	}
	else
	{
		fd = open(file, O_RDONLY);
		if (fd == -1)
		{
			err = errno;
			ft_print_error(prog, file, strerror(err));
			*exit_status = 1;
		}
		else
		{
			if (ft_cat_fd(fd, prog, file) == -1)
				*exit_status = 1;
			close(fd);
		}
	}
}

int	main(int argc, char **argv)
{
	int	i;
	int	exit_status;

	exit_status = 0;
	if (argc == 1)
	{
		if (ft_cat_fd(0, argv[0], NULL) == -1)
			exit_status = 1;
	}
	else
	{
		i = 1;
		while (i < argc)
		{
			ft_cat_file(argv[0], argv[i], &exit_status);
			i++;
		}
	}
	return (exit_status);
}
