/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kmahanin <kmahanin@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:45:03 by kmahanin          #+#    #+#             */
/*   Updated: 2026/12/04 14:48:18 by kmahanin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "libft/libft.h"
# include <stdarg.h>

int	ft_printf(const char *content, ...);
int	special_manager(const char key, va_list *ap);
int	ft_putnbr_base(long n, char *base);
int	ft_putptr(void *ptr);
int	ft_putstr(char *s);

#endif
