/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 22:06:09 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/12 11:13:14 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t	i;
	char	*calloc;

	if (size * nmemb <= 0)
	{
		calloc = malloc(1);
		calloc[0] = '\0';
		return (calloc);
	}
	calloc = malloc(sizeof(size_t) * (size * nmemb));
	if (!calloc)
		return (NULL);
	i = -1;
	while (++i < (size * nmemb))
		calloc[i] = '\0';
	return (calloc);
}
