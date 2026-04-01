/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 23:43:59 by jda-cost          #+#    #+#             */
/*   Updated: 2025/07/11 20:18:10 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_words(const char *s, char c)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

static char	*malloc_word(const char *s, char c)
{
	int		len;
	int		i;
	char	*word;

	len = 0;
	i = 0;
	while (s[len] && s[len] != c)
		len++;
	word = (char *)malloc((len + 1) * sizeof(char));
	if (!word)
		return (NULL);
	while (i < len)
	{
		word[i] = s[i];
		i++;
	}
	word[len] = '\0';
	return (word);
}

static int	split_words(char **split, const char **s, char c, int *i)
{
	while (**s)
	{
		if (**s != c)
		{
			split[*i] = malloc_word(*s, c);
			if (!split[*i])
				return (0);
			(*i)++;
			while (**s && **s != c)
				(*s)++;
		}
		else
			(*s)++;
	}
	return (1);
}

static void	free_all(char **split, int i)
{
	while (i > 0)
	{
		i--;
		free(split[i]);
	}
	free(split);
}

char	**ft_split(char const *s, char c)
{
	int		words;
	int		i;
	char	**split;

	if (!s)
		return (NULL);
	words = count_words(s, c);
	split = (char **)malloc((words + 1) * sizeof(char *));
	if (!split)
		return (NULL);
	i = 0;
	if (!split_words(split, &s, c, &i))
	{
		free_all(split, i);
		return (NULL);
	}
	split[i] = NULL;
	return (split);
}
