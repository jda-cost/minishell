/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parcer.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 12:35:01 by jda-cost          #+#    #+#             */
/*   Updated: 2026/02/12 16:14:00 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->argv = NULL;
	cmd->redirs = NULL;
	cmd->next = NULL;
	cmd->in_fd = 0;
	cmd->out_fd = 1;
	return (cmd);
}

void	add_word_to_cmd(t_cmd *cmd, char *word)
{
	char	**new_argv;
	int		len;
	int		i;

	len = 0;
	if (cmd->argv)
	{
		while (cmd->argv && cmd->argv[len])
			len++;
	}
	new_argv = malloc(sizeof(char *) * (len + 2));
	if (!new_argv)
		return ;
	i = 0;
	while (i < len)
	{
		new_argv[i] = cmd->argv[i];
		i++;
	}
	new_argv[len] = ft_strdup(word);
	new_argv[len + 1] = NULL;
	if (cmd->argv)
		free(cmd->argv);
	cmd->argv = new_argv;
}

void	add_redir_to_cmd(t_cmd *cmd, t_token_type type, char *filename)
{
	t_redir		*tmp;
	t_redir		*new;

	new = malloc(sizeof(t_redir));
	new->type = type;
	new->file = ft_strdup(filename);
	new->next = NULL;
	if (!cmd->redirs)
		cmd->redirs = new;
	else
	{
		tmp = cmd->redirs;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}
