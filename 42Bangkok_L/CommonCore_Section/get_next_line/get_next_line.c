/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:34:03 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/17 20:23:51 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*cut_plate(char **bowl)
{
	size_t	len;
	char	*remaining;
	char	*plate;
	char	*nl;

	nl = gnl_strchr(*bowl, '\n');
	if (nl)
		len = (nl - *bowl) + 1;
	else
		len = gnl_strlen(*bowl);
	plate = gnl_substr(*bowl, 0, len);
	remaining = gnl_substr(*bowl, len, gnl_strlen(*bowl));
	if (!plate || !remaining)
		return (gnl_free_null(bowl, NULL, remaining, plate));
	free(*bowl);
	*bowl = remaining;
	return (plate);
}

static int	fill_bowl(int fd, char **bowl, char *spoon)
{
	ssize_t	n;
	size_t	size[2];

	if (*bowl && gnl_strchr(*bowl, '\n'))
		return (1);
	size[0] = 0;
	if (*bowl)
		size[0] = gnl_strlen(*bowl);
	size[1] = 0;
	spoon[0] = '\0';
	n = 1;
	while (n > 0 && !gnl_strchr(spoon, '\n'))
	{
		n = read(fd, spoon, BUFFER_SIZE);
		if (n == -1)
			return (gnl_free_zero(bowl));
		spoon[n] = '\0';
		if (!gnl_append(bowl, size, spoon, n))
			return (0);
	}
	return (1);
}

char	*get_next_line(int fd)
{
	char		*spoon;
	static char	*bowl;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	spoon = malloc((size_t)BUFFER_SIZE + 1);
	if (!spoon)
		return (gnl_free_null(&bowl, NULL, NULL, NULL));
	if (!fill_bowl(fd, &bowl, spoon))
		return (gnl_free_null(&bowl, spoon, NULL, NULL));
	free(spoon);
	if (!bowl || !bowl[0])
		return (gnl_free_null(&bowl, NULL, NULL, NULL));
	return (cut_plate(&bowl));
}

int	gnl_free_zero(char **bowl)
{
	free(*bowl);
	*bowl = NULL;
	return (0);
}

void	gnl_copy(char *dst, const char *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		dst[i] = src[i];
		i++;
	}
}
