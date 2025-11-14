/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 22:28:43 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/14 01:36:38 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_words(char const *s, char c)
{
	unsigned int	i;
	unsigned int	nb_words;

	i = 0;
	nb_words = 0;
	while (s[i] != '\0')
	{
		if (s[i] != c && (s[i + 1] == c || s[i + 1] == '\0'))
			nb_words++;
		i++;
	}
	return (nb_words);
}

static int	ft_split_word(char **t_w, char const *s, char c, int nb_words)
{
	unsigned int	i_start;
	unsigned int	i_end;

	i_start = 0;
	i_end = 0;
	while ((s[i_end] != '\0'))
	{
		if ((s[i_end] == c) || (s[i_end] == '\0'))
			i_start = i_end + 1;
		if (s[i_end] != c && (s[i_end + 1] == c || s[i_end + 1] == '\0'))
		{
			t_w[nb_words] = malloc(sizeof(char *) * (i_end - i_start + 2));
			if (!t_w[nb_words])
			{
				while (nb_words++)
					free(t_w[nb_words]);
				return (0);
			}
			ft_strlcpy(t_w[nb_words], &s[i_start], (i_end - i_start + 2));
			nb_words++;
		}
		i_end++;
	}
	t_w[nb_words] = "\0";
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**total_words;

	if (!s)
		return (0);
	total_words = malloc(sizeof(char) * (count_words(s, c) + 1));
	if (!total_words)
		return (0);
	while (!ft_split_word(total_words, s, c, 0))
		return (0);
	return (total_words);
}
/*
int	main(void)
{
	// split
	printf("\n---- split ----\n");
	char	**result;
	int		i;

	printf("Hello World    !! :\n");
	result = ft_split("Hello World    !!", ' ');
	i = -1;
	while (i++, result[i] != 0)
		printf("%d => %s\n", i, result[i]);

	printf("\naaaa bbbb..cccc .dddd!!eeee :\n");
	result = ft_split("aaaa bbbb..cccc .dddd!!eeee", '.');
	i = -1;
	while (i++, result[i] != 0)
		printf("%d => %s\n", i, result[i]);

}*/
