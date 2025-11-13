/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 22:30:42 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/13 21:58:05 by mvignes          ###   ########.fr       */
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

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*cpy;
	int		i;
	int		j;
	int		size;

	i = -1;
	size = 0;
	while (s1[++i])
		size += ft_verif_set(s1[i], set);
	size += 1;
	cpy = malloc(sizeof(char) * size);
	i = 0;
	j = 0;
	while (s1[i])
	{
		if (ft_verif_set(s1[i], set) == 1)
		{
			cpy[j] = s1[i];
			j++;
		}
		i++;
	}
	cpy[i] = '\0';
	return (cpy);
}

/*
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
	return (i + 1);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*cpy;
	int		i;
	int		start;
	int		size;

	start = ft_sup_set_l(s1, set);
	size = ft_sup_set_r(s1, set) - start;
	cpy = malloc(sizeof(char) * size + 1);
	if (!cpy)
		return (NULL);
	i = 0;
	cpy[i] = '\0';
	if (ft_strlen(s1) == 0)
		return (cpy);
	while (i < size + 1)
	{
		cpy[i] = s1[start];
		i++;
		start++;
	}
	cpy[i] = '\0';
	return (cpy);
}

int	main(void)
{
	char	*r;

	r = ft_strtrim("test", "");
	printf("%s\n", r);
}*/
