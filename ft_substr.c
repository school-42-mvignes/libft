/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 22:31:00 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/14 13:56:07 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_size(char const *s, unsigned int start, size_t len)
{
	size_t	size;

	if ((int)start < 0)
		start = 0;
	size = ft_strlen(&s[start]);
	if (size > len)
		size = len;
	if (start > ft_strlen(s))
		size = 0;
	return (size);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*new;
	size_t	i;
	size_t	size;

	size = ft_size(s, (int)start, len);
	new = malloc(sizeof(char) * (size) + 1);
	if (!new)
		return (NULL);
	new[0] = '\0';
	if ((start >= ft_strlen(s)))
		return (new);
	i = 0;
	while ((s[start] != '\0') && (i < size))
		new[i++] = s[start++];
	new[i] = '\0';
	return (new);
}
/*
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*new;
	size_t	i;
	size_t size;

	size = ft_strlen(&s[start]);
	if (size > len)
		size = len;
	if (start > ft_strlen(s))
		size = 0;
	new = malloc(sizeof(char) * (size) + 1);
	if (!new)
		return (NULL);
	if (!s || !len || (start + 1 > ft_strlen(s)))
	{
		new[0] = '\0';
		return(new);
	}
	i = 0;
	while ((s[start] != '\0') && (i < size))
		new[i++] = s[start++];
	new[i] = '\0';
	return (new);
}

int main(void)
{
	char *s = ft_substr("hola", -1, 0);
	printf("%s", s);
}*/
