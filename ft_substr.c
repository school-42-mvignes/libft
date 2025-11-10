/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 22:31:00 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/11 21:24:09 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*new;
	size_t	i;

	if (len <= 0)
		return (NULL);
	new = malloc(sizeof(char) * len);
	if (!new)
		return (NULL);
	i = 0;
	while (s[start] || len < 0)
	{
		new[i] = s[start];
		start++;
		i++;
	}
	return (new);
}
