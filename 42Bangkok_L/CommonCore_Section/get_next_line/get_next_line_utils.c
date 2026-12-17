/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 19:36:03 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/17 12:03:55 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

int	gnl_append(char **bowl, size_t *size, char *s, size_t n)
{
	char	*new;
	size_t	i;

	if (size[0] + n + 1 > size[1])
	{
		size[1] = (size[0] + n + 1) * 2;
		new = malloc(size[1]);
		if (!new)
			return (gnl_free_zero(bowl));
		i = 0;
		while (i < size[0])
		{
			new[i] = (*bowl)[i];
			i++;
		}
		free(*bowl);
		*bowl = new;
	}
	i = 0;
	while (i < n)
		(*bowl)[size[0]++] = s[i++];
	(*bowl)[size[0]] = '\0';
	return (1);
}

size_t	ft_strlen(const char *str)
{
	size_t	n;

	n = 0;
	while (*str != '\0')
	{
		str++;
		n++;
	}
	return (n);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	s_len;
	size_t	i;
	char	*sstr;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start > s_len)
		start = s_len;
	if (len > s_len - start)
		len = s_len - start;
	sstr = malloc(sizeof(char) * (len + 1));
	if (!sstr)
		return (NULL);
	i = 0;
	while (len > i)
	{
		sstr[i] = s[start + i];
		i++;
	}
	sstr[i] = '\0';
	return (sstr);
}

char	*gnl_free_null(char **bowl, char *spoon, char *remaining, char *plate)
{
	if (*bowl)
	{
		free(*bowl);
		*bowl = NULL;
	}
	if (spoon)
		free(spoon);
	if (remaining)
		free(remaining);
	if (plate)
		free(plate);
	return (NULL);
}
