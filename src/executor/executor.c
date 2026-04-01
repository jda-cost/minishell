/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 17:18:03 by jda-cost          #+#    #+#             */
/*   Updated: 2026/02/26 00:00:00 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char *name)
{
	if (!name)
		return (0);
	return (ft_strcmp(name, "echo") == 0
		|| ft_strcmp(name, "cd") == 0
		|| ft_strcmp(name, "pwd") == 0
		|| ft_strcmp(name, "export") == 0
		|| ft_strcmp(name, "unset") == 0
		|| ft_strcmp(name, "env") == 0
		|| ft_strcmp(name, "exit") == 0
		|| ft_strcmp(name, "history") == 0);
}

int	exec_builtin(t_cmd *cmd, char ***env)
{
	char	*name;

	name = cmd->argv[0];
	if (ft_strcmp(name, "echo") == 0)
		return (builtin_echo(cmd->argv));
	if (ft_strcmp(name, "cd") == 0)
		return (builtin_cd(cmd->argv, env));
	if (ft_strcmp(name, "pwd") == 0)
		return (builtin_pwd());
	if (ft_strcmp(name, "export") == 0)
		return (builtin_export(cmd->argv, env));
	if (ft_strcmp(name, "unset") == 0)
		return (builtin_unset(cmd->argv, *env));
	if (ft_strcmp(name, "env") == 0)
		return (builtin_env(*env));
	if (ft_strcmp(name, "exit") == 0)
		return (builtin_exit(cmd->argv));
	if (ft_strcmp(name, "history") == 0)
	{
		builtin_history();
		return (0);
	}
	return (1);
}

int	count_cmds(t_cmd *cmd)
{
	int	n;

	n = 0;
	while (cmd)
	{
		n++;
		cmd = cmd->next;
	}
	return (n);
}
