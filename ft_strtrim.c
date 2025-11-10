/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 22:30:42 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/12 09:57:11 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_verif_set(char c, char const *set)
{
	int	i;

	i = 0;
	while (set[i] != '\0')
	{
		if (c == set[i])
			return (0);
		i++;
	}
	return (1);
}

static int	ft_sup_set_l(char const *s, char const *set)
{
	int	i;

	i = 0;
	while (ft_verif_set(s[i], set) == 0)
		i++;
	return (i);
}

static int	ft_sup_set_r(char const *s, char const *set)
{
	int	i;

	i = (ft_strlen(s) - 1);
	while (ft_verif_set(s[i], set) == 0)
		i--;
	return (i);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*cpy;
	int		i;
	int		start;
	int		size;

	start = ft_sup_set_l(s1, set);
	size = ft_sup_set_r(s1, set) - start;
	cpy = malloc(sizeof(char) * (size + 1));
	if (!cpy)
		return (NULL);
	i = 0;
	while (i < size + 1)
	{
		cpy[i] = s1[start];
		i++;
		start++;
	}
	cpy[i] = '\0';
	return (cpy);
}
