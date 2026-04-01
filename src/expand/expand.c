/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dquissan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 00:00:00 by dquissan          #+#    #+#             */
/*   Updated: 2026/03/17 00:00:00 by dquissan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*append_str(char *res, const char *add)
{
	char	*tmp;

	if (!res || !add)
		return (res);
	tmp = ft_strjoin(res, add);
	free(res);
	return (tmp);
}

char	*get_exit_str(void)
{
	char	*str;

	str = ft_itoa(g_exit_status);
	if (!str)
		return (ft_strdup("0"));
	return (str);
}

char	*collect_var(char *arg, int *i, char **env)
{
	int		start;
	char	*name;
	char	*val;

	start = *i;
	while (arg[*i] && (ft_isalnum(arg[*i]) || arg[*i] == '_'))
		(*i)++;
	name = ft_substr(arg, start, *i - start);
	if (!name)
		return (ft_strdup(""));
	val = env_get(env, name);
	free(name);
	if (!val)
		return (ft_strdup(""));
	return (ft_strdup(val));
}

void	expand_cmds(t_cmd *cmd, char **env)
{
	char	*expanded;
	int		i;

	while (cmd)
	{
		i = 0;
		while (cmd->argv && cmd->argv[i])
		{
			expanded = expand_arg(cmd->argv[i], env);
			free(cmd->argv[i]);
			cmd->argv[i] = expanded;
			i++;
		}
		cmd = cmd->next;
	}
}
