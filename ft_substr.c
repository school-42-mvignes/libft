/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 22:31:00 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/12 21:28:53 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*new;
	size_t	i;
	size_t size;

	size = ft_strlen(&s[start]);
	if (!s || !len || (start + 1 >= ft_strlen(s)))
		return (NULL);
	new = malloc(sizeof(char) * (size) + 1);
	if (!new)
		return (NULL);
	i = 0;
	while ((s[start] != '\0') && (i < len) && (i < size))
	{
		new[i] = s[start];
		start++;
		i++;
	}
	new[i] = '\0';
	return (new);
}
