/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sinal_part.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 09:31:59 by jda-cost          #+#    #+#             */
/*   Updated: 2026/03/27 09:33:09 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_pipe_loop(t_token *tmp)
{
	while (tmp)
	{
		if (tmp->type == T_PIPE)
		{
			if (!tmp->next || tmp->next->type == T_PIPE)
			{
				printf("minishell: syntax error near unexpected token `|'\n");
				g_exit_status = 2;
				return (1);
			}
		}
		tmp = tmp->next;
	}
	return (0);
}

int	syntax_pipe_error(t_token *tokens)
{
	if (!tokens)
		return (0);
	if (tokens->type == T_PIPE)
	{
		printf("minishell: syntax error near unexpected token `|'\n");
		g_exit_status = 2;
		return (1);
	}
	return (check_pipe_loop(tokens));
}
