/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hexdump.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_HEXDUMP_H
# define FT_HEXDUMP_H

# include <unistd.h>
# include <fcntl.h>
# include <errno.h>
# include <string.h>

typedef struct s_hexdump
{
	unsigned char	line[16];
	unsigned char	prev[16];
	int				line_len;
	unsigned long	total_bytes;
	int				in_star_run;
	int				has_prev;
	int				files;
	int				failed;
	int				status;
}	t_hexdump;

void	ft_putstr_fd(int fd, char *str);
void	ft_print_error(char *prog, char *file, char *err_str);
void	ft_print_all_failed(char *prog);
void	init_hexdump(t_hexdump *h);
int		run_files(char **argv, t_hexdump *h);
void	ft_puthex(unsigned long val, int width);
void	print_line(unsigned long offset, unsigned char *line, int len);
int		hexdump_file(char *file, t_hexdump *h, char *prog);
void	hexdump_flush(t_hexdump *h);
int		lines_equal(unsigned char *a, unsigned char *b, int len);
int		hexdump_err(char *prog, char *file, int fd);

#endif
