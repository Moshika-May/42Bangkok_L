/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akononen <akononen@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 21:39:27 by akononen          #+#    #+#             */
/*   Updated: 2026/07/30 17:28:31 by akononen         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_string_size(char *str)
{
	int	ln;

	ln = 0;
	while (str[ln])
	{
		ln++;
	}
	return (ln);
}

int	ft_total_size(char **strs, int size)
{
	int	accum;
	int	ind;

	accum = 0;
	ind = 0;
	while (ind < size)
	{
		accum += ft_string_size(strs[ind]);
		ind++;
	}
	return (accum);
}

char	*ft_copy(char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i])
	{
		dest[i] = src[i];
		i++;
	}
	return (&dest[i]);
}

char	*ft_empty_str(void)
{
	char	*res;

	res = malloc(1);
	if (!res)
		return (NULL);
	res[0] = '\0';
	return (res);
}

char	*ft_strjoin(int size, char **strs, char *sep)
{
	char	*res;
	char	*ptr;
	int		i;

	if (size == 0)
	{
		return (ft_empty_str());
	}
	res = malloc(1 + (size - 1) * ft_string_size(sep) + ft_total_size(strs,
				size));
	ptr = res;
	i = 0;
	while (i < size)
	{
		if (i > 0)
		{
			ptr = ft_copy(ptr, sep);
		}
		ptr = ft_copy(ptr, strs[i]);
		i++;
	}
	*ptr = '\0';
	return (res);
}
