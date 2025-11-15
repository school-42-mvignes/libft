/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 22:28:43 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/14 20:36:49 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_w(char const *s, char c)
{
	size_t	i;
	size_t	start;
	size_t	nb_words;

	nb_words = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		start = i;
		while (s[i] && s[i] != c)
			i++;
		if (i > start)
			nb_words++;
	}
	return (nb_words);
}

char	**ft_split(char const *s, char c)
{
	char	**total_words;
	int		nb_words;
	int		start;
	int		i;

	total_words = malloc(sizeof(char *) * (count_w(s, c) + 1));
	if (!total_words)
		return (0);
	total_words[0] = 0;
	nb_words = 0;
	i = 0;
	while (s[i])
	{
		while (s[i] && s[i] == c)
			i++;
		start = i;
		while (s[i] && s[i] != c)
			i++;
		if (i > start)
			total_words[nb_words++] = ft_substr(s, start, i - start);
	}
	total_words[nb_words] = 0;
	return (total_words);
}
