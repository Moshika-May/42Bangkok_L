/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_ultimate_range.c                               :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: username <username@student.42tokyo.jp>    #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/07/29 15:10:08 by username         #+#    #+#              */
/*   Updated: 2026/07/29 15:31:48 by username        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

int	ft_ultimate_range(int **range, int min, int max)
{
	int	i;

	if (min >= max)
	{
		*range = NULL;
		return (0);
	}
	*range = (int *) malloc((max - min) * sizeof(int));
	if (*range == NULL)
		return (-1);
	i = 0;
	while (min < max)
	{
		(*range)[i] = min;
		min++;
		i++;
	}
	return (i);
}
// #include <stdio.h>

// int	main(void)
// {
// 	int	*range;
// 	int	size;
// 	int	i;

// 	size = ft_ultimate_range(&range, 3, 8);
// 	if (size == -1)
// 	{
// 		printf("Memory allocation failed.\n");
// 		return (1);
// 	}
// 	printf("Returned size: %d\n", size);
// 	if (range == NULL)
// 		printf("range is NULL\n");
// 	else
// 	{
// 		printf("Array: ");
// 		i = 0;
// 		while (i < size)
// 		{
// 			printf("%d ", range[i]);
// 			i++;
// 		}
// 		printf("\n");
// 		free(range);
// 	}
// 	return (0);
// }
