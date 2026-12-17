/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:11:57 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/17 20:23:55 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*get_next_line(int fd);
char	*gnl_strchr(const char *s, int c);
int		gnl_append(char **bowl, size_t *size, char *s, size_t n);
size_t	gnl_strlen(const char *str);
char	*gnl_substr(char const *s, unsigned int start, size_t len);
int		gnl_free_zero(char **bowl);
char	*gnl_free_null(char **bowl, char *spoon, char *remaining, char *plate);
void	gnl_copy(char *dst, const char *src, size_t n);

#endif
