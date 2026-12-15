/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tail.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_TAIL_H
# define FT_TAIL_H

# include <unistd.h>
# include <fcntl.h>
# include <errno.h>
# include <string.h>

typedef struct s_tail
{
	char	*prog;
	int		count;
	int		file_cnt;
	int		printed;
}	t_tail;

void	ft_putstr_fd(int fd, char *str);
void	ft_print_open_error(char *prog, char *file, char *err_str);
void	ft_print_read_error(char *prog, char *file, char *err_str);
void	ft_print_invalid_bytes(char *prog, char *count_str);
int		ft_tail_fd(int fd, int buf_size);
int		parse_args(char **argv, int *count, char **files, int *file_cnt);

#endif
