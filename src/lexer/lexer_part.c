/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_part.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 13:41:38 by jda-cost          #+#    #+#             */
/*   Updated: 2026/02/27 00:00:00 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	add_token(t_token **tokens, char *value, t_token_type type)
{
	t_token	*new;
	t_token	*tmp;

	new = malloc(sizeof(t_token));
	if (!new)
		return ;
	new->value = value;
	new->type = type;
	new->next = NULL;
	if (!*tokens)
	{
		*tokens = new;
		return ;
	}
	tmp = *tokens;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

int	get_operator_type(char *line, int *i)
{
	if (line[*i] == '|')
		return ((*i)++, T_PIPE);
	if (line[*i] == '<')
	{
		if (line[*i + 1] == '<')
			return ((*i) += 2, T_REDIR_2_IN);
		return ((*i)++, T_REDIR_IN);
	}
	if (line[*i] == '>')
	{
		if (line[*i + 1] == '>')
			return ((*i) += 2, T_REDIR_2_OUT);
		return ((*i)++, T_REDIR_OUT);
	}
	return (T_WORD);
}

t_token	*lexer(char *line)
{
	t_token	*tokens;
	int		i;

	tokens = NULL;
	i = 0;
	while (line[i])
	{
		skip_spaces(line, &i);
		if (!line[i])
			break ;
		if (is_operator(line[i]))
			add_token(&tokens, ft_strdup(""), get_operator_type(line, &i));
		else
			add_token(&tokens, extract_word(line, &i), T_WORD);
	}
	return (tokens);
}
