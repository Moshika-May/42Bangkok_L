/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:34:03 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/05 21:20:56 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*cut_plate(char **bowl)
{
	size_t	len;
	char	*remaining;
	char	*plate;
	char	*nl;

	nl = ft_strchr(*bowl, '\n');
	if (nl)
		len = (nl - *bowl) + 1;
	else
		len = ft_strlen(*bowl);
	plate = ft_substr(*bowl, 0, len);
	remaining = ft_substr(*bowl, len, ft_strlen(*bowl));
	if (!plate || !remaining)
		return (free(plate), free(remaining), NULL);
	free(*bowl);
	*bowl = remaining;
	return (plate);
}

static int	fill_bowl(int fd, char **bowl, char *spoon)
{
	ssize_t	n;
	char	*tmp;

	n = 1;
	while ((!*bowl || !ft_strchr(*bowl, '\n')) && n > 0)
	{
		n = read(fd, spoon, BUFFER_SIZE);
		if (n == -1)
			return (free(*bowl), *bowl = NULL, 0);
		spoon[n] = '\0';
		tmp = gnl_strjoin(*bowl, spoon);
		if (!tmp)
			return (0);
		free(*bowl);
		*bowl = tmp;
	}
	return (1);
}

char	*get_next_line(int fd)
{
	char		*spoon;
	static char	*bowl;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	spoon = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!spoon)
		return (NULL);
	if (!fill_bowl(fd, &bowl, spoon))
		return (free(spoon), NULL);
	free(spoon);
	if (!bowl || !bowl[0])
		return (free(bowl), bowl = NULL, NULL);
	return (cut_plate(&bowl));
}
