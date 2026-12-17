/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cninyawe <cninyawe@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/21 22:17:29 by cninyawe          #+#    #+#             */
/*   Updated: 2026/09/21 22:25:53 by cninyawe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*cur_node;
	t_list	*next_node;

	if (!lst || !*lst)
		return ;
	cur_node = *lst;
	while (cur_node->next)
	{
		next_node = cur_node->next;
		ft_lstdelone(cur_node, del);
		cur_node = next_node;
	}
	ft_lstdelone(cur_node, del);
	*lst = (t_list *)0;
}
