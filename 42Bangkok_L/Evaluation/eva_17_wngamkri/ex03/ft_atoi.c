/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wngamkri <wngamkri@student.42.fr>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-07-14 03:26:59 by wngamkri          #+#    #+#             */
/*   Updated: 2026-07-14 03:26:59 by wngamkri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_isspace(char c)
{
	if (c == ' '
		|| c == '\t'
		|| c == '\n'
		|| c == '\v'
		|| c == '\f'
		|| c == '\r')
		return (1);
	return (0);
}

int	ft_is_numbers(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	ft_atoi(char *str)
{
	int	i;
	int	sign;
	int	result;

	i = 0;
	sign = 1;
	result = 0;
	while (ft_isspace(str[i]))
		i++;
	while (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	while (ft_is_numbers(str[i]))
	{
		result = (result * 10) + (str[i] - '0');
		i++;
	}
	return (result * sign);
}

// #include <stdio.h>
// #include <stdlib.h>

// int		main(void)
// {
//     printf("ft_atoi X atoi\n");
// 	printf("    %d X", ft_atoi("   --123"));
// 	printf(" %d\n", atoi("         --123"));
// 	printf("   %d X", ft_atoi("    -123"));
// 	printf(" %d\n", atoi("         -123"));
// 	printf("      %d X", ft_atoi(" --342"));
// 	printf(" %d\n", atoi("         --342"));
// 	printf("      %d X", ft_atoi(" ++342"));
// 	printf(" %d\n", atoi("         ++342"));
// 	printf("      %d X", ft_atoi(" +-342"));
// 	printf(" %d\n", atoi("         +-342"));
// 	return (0);
// }
