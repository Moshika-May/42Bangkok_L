/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:47:37 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/03 15:27:34 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdio.h>

int	sum(int count, ...)
{
	va_list	ap;
	int		total;
	int		i;

	va_start(ap, count);
	i = 0;
	while (i < count)
	{
		total += va_arg(ap, int);
		i++;
	}
	va_end(ap);
	return (total);
}

int	main(void)
{
	printf("SUM=%d\n", sum(3, 10, 20, 30));
}
