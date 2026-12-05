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
	free(*bowl);
	*bowl = remaining;
	return (plate);
}

char	*get_next_line(int fd)
{
	ssize_t		n;
	char		*spoon;
	static char	*bowl;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	spoon = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!spoon)
		return (NULL);
	n = 1;
	while ((!bowl || !ft_strchr(bowl, '\n')) && n > 0)
	{
		n = read(fd, spoon, BUFFER_SIZE);
		if (n == -1)
			return (free(spoon), free(bowl), bowl = NULL, NULL);
		spoon[n] = '\0';
		bowl = gnl_strjoin(bowl, spoon);
	}
	free(spoon);
	if (!bowl || !bowl[0])
		return (free(bowl), bowl = NULL, NULL);
	return (cut_plate(&bowl));
}
