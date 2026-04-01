/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_part.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 13:48:03 by jda-cost          #+#    #+#             */
/*   Updated: 2026/03/24 13:48:05 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_redirection(t_token **tokens, t_cmd *current, t_cmd *head)
{
	if (!(*tokens)->next || (*tokens)->next->type != T_WORD)
	{
		fprintf(stderr, "Syntax error near token\n");
		free_cmds(head);
		return (1);
	}
	add_redir_to_cmd(current, (*tokens)->type, (*tokens)->next->value);
	*tokens = (*tokens)->next;
	return (0);
}

static int	process_token(t_token **tokens, t_cmd **current, t_cmd *head)
{
	if ((*tokens)->type == T_WORD)
		add_word_to_cmd(*current, (*tokens)->value);
	else if ((*tokens)->type == T_PIPE)
	{
		(*current)->next = new_cmd();
		*current = (*current)->next;
	}
	else if ((*tokens)->type == T_REDIR_IN
		|| (*tokens)->type == T_REDIR_OUT
		|| (*tokens)->type == T_REDIR_2_IN
		|| (*tokens)->type == T_REDIR_2_OUT)
	{
		if (handle_redirection(tokens, *current, head))
			return (1);
	}
	return (0);
}

t_cmd	*parser(t_token *tokens)
{
	t_cmd	*head;
	t_cmd	*current;

	if (!tokens)
		return (NULL);
	head = new_cmd();
	current = head;
	while (tokens)
	{
		if (process_token(&tokens, &current, head))
			return (NULL);
		tokens = tokens->next;
	}
	return (head);
}
