/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nizhurav <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 05:34:35 by nizhurav          #+#    #+#             */
/*   Updated: 2026/12/13 05:34:36 by nizhurav         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *fmt, ...);
int	ft_putchar(char c);
int	ft_putstr(const char *str);
int	ft_putnbr(long nb);
int	ft_puthex(unsigned long n, char type);
int	ft_putptr(void *ptr);
int	ft_putunsign(unsigned int n);

#endif
