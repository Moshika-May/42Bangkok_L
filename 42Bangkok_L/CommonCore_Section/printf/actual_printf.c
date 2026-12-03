/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actual_printf.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:57:28 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/03 14:27:15 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

int	main(void)
{
	char			*s;
	unsigned long	addr;
	unsigned char	low;

	s = "hello";
	addr = (unsigned long)s;
	low = (unsigned char)addr;
	printf("Biggest test: cspdiuxX%");
	printf("Base line: %c\n", s);
	printf("full address : %p\n", (void *)s);
	printf("as integer   : %lx\n", addr);
	printf("low byte     : %x\n", low);
	printf("my %%c        : %c\n", low);
	printf("wrong %%c     : %c\n", s);
	return (0);
}
