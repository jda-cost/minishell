/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 13:26:14 by jda-cost          #+#    #+#             */
/*   Updated: 2026/01/29 13:41:24 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	skip_spaces(char *line, int *i)
{
	while (line[*i] == ' ' || line[*i] == '\t')
		(*i)++;
}

int	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

int	word_len(char *line, int i)
{
	int		len;
	char	quote;

	len = 0;
	while (line[i] && !is_operator(line[i]) && line[i] != ' ')
	{
		if (line[i] == '\'' || line[i] == '"')
		{
			quote = line[i++];
			while (line[i] && line[i] != quote)
			{
				len++;
				i++;
			}
			if (line[i] == quote)
				i++;
		}
		else
		{
			len++;
			i++;
		}
	}
	return (len);
}

int	check_quotes(char *line)
{
	int		i;
	char	quote;

	i = 0;
	quote = 0;
	while (line[i])
	{
		if ((line[i] == '\'' || line[i] == '"') && quote == 0)
			quote = line[i];
		else if (line[i] == quote)
			quote = 0;
		i++;
	}
	return (quote);
}

char	*extract_word(char *line, int *i)
{
	int		len;
	char	quote;
	char	*res;
	int		j;

	j = 0;
	len = word_len(line, *i);
	res = malloc(len + 1);
	if (!res)
		return (NULL);
	while (line[*i] && !is_operator(line[*i]) && line[*i] != ' ')
	{
		if (line[*i] == '\'' || line[*i] == '"')
		{
			quote = line[(*i)++];
			while (line[*i] && line[*i] != quote)
				res[j++] = line[(*i)++];
			if (line[*i] == quote)
				(*i)++;
		}
		else
			res[j++] = line[(*i)++];
	}
	res[j] = '\0';
	return (res);
}
