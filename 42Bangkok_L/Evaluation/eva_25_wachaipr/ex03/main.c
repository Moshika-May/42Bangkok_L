/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wachaipr <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/30 18:00:00 by wachaipr          #+#    #+#             */
/*   Updated: 2026/07/30 18:00:00 by wachaipr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_hexdump.h"

int	main(int argc, char **argv)
{
	t_hexdump	h;

	(void)argc;
	init_hexdump(&h);
	run_files(argv, &h);
	hexdump_flush(&h);
	if (h.files > 0 && h.files == h.failed)
	{
		ft_print_all_failed(argv[0]);
		return (1);
	}
	return (h.status);
}
