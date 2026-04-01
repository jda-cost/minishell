/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sinal.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 13:19:37 by jda-cost          #+#    #+#             */
/*   Updated: 2026/02/24 13:19:40 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_sigint(int sig)
{
	(void)sig;
	g_exit_status = 130;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	init_sinal(void)
{
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, SIG_IGN);
}

static int	check_redi_loop(t_token *tmp)
{
	while (tmp)
	{
		if ((tmp->type == T_REDIR_IN
				|| tmp->type == T_REDIR_OUT
				|| tmp->type == T_REDIR_2_IN
				|| tmp->type == T_REDIR_2_OUT) && !tmp->next)
		{
			printf("minishell: syntax error near unexpected token"
				"`>, <, >>, <<'\n");
			g_exit_status = 2;
			return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

int	syntax_redi_error(t_token *tokens)
{
	if (!tokens)
		return (0);
	if (tokens->type == T_REDIR_IN || tokens->type == T_REDIR_OUT)
	{
		printf("minishell: syntax error near unexpected token `newline'\n");
		g_exit_status = 2;
		return (1);
	}
	return (check_redi_loop(tokens));
}
