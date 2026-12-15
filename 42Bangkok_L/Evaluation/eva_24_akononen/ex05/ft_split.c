/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akononen <akononen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/14 20:34:12 by akononen          #+#    #+#             */
/*   Updated: 2026/07/30 17:28:21 by akononen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int	ft_is_sep(char c, char *charset)
{
	int	ind;

	ind = 0;
	while (charset[ind] != '\0')
	{
		if (charset[ind] == c)
			return (1);
		ind++;
	}
	return (0);
}

int	ft_count_words(char *str, char *charset)
{
	int	ind;
	int	words;

	ind = 0;
	words = 0;
	while (str[ind] != '\0')
	{
		if (!ft_is_sep(str[ind], charset))
		{
			words++;
			while (str[ind] != '\0' && !ft_is_sep(str[ind], charset))
				ind++;
		}
		else
			ind++;
	}
	return (words);
}

char	*ft_word_dup(char *str, char *charset)
{
	char	*word;
	int		len;
	int		ind;

	len = 0;
	while (str[len] != '\0' && !ft_is_sep(str[len], charset))
		len++;
	word = malloc(sizeof(char) * (len + 1));
	if (word == 0)
		return (0);
	ind = 0;
	while (ind < len)
	{
		word[ind] = str[ind];
		ind++;
	}
	word[ind] = '\0';
	return (word);
}

char	**ft_split(char *str, char *charset)
{
	char	**res;
	int		ind;
	int		word;

	res = malloc(sizeof(char *) * (ft_count_words(str, charset) + 1));
	if (res == 0)
		return (0);
	ind = 0;
	word = 0;
	while (str[ind] != '\0')
	{
		if (!ft_is_sep(str[ind], charset))
		{
			res[word] = ft_word_dup(&str[ind], charset);
			word++;
			while (str[ind] != '\0' && !ft_is_sep(str[ind], charset))
				ind++;
		}
		else
			ind++;
	}
	res[word] = 0;
	return (res);
}
