/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 14:59:18 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/15 17:08:24 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*cpy;
	t_list	*tmp;
	
	cpy = 0;
	while (lst)
	{
		tmp = ft_lstnew(f((lst)->content));
		if (!tmp)
		{
			ft_lstclear(&cpy,del);
			del(f((lst)->content));
			return(0);
		}
		ft_lstadd_back(&cpy, tmp);
		lst = lst->next;
	}
	return (cpy);
}
