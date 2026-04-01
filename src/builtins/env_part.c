/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_part.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/18 15:32:06 by jda-cost          #+#    #+#             */
/*   Updated: 2026/03/18 15:33:27 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <minishell.h>

static int	env_add(char ***env, char *new_entry)
{
	int		count;
	char	**new_env;
	int		i;

	count = env_count(*env);
	new_env = malloc(sizeof(char *) * (count + 2));
	if (!new_env)
		return (1);
	i = 0;
	while (i < count)
	{
		new_env[i] = (*env)[i];
		i++;
	}
	new_env[count] = new_entry;
	new_env[count + 1] = NULL;
	free(*env);
	*env = new_env;
	return (0);
}

int	env_set(char ***env, const char *name, const char *value)
{
	int		idx;
	char	*new_entry;
	char	*tmp;

	tmp = ft_strjoin(name, "=");
	if (!tmp)
		return (1);
	new_entry = ft_strjoin(tmp, value);
	free(tmp);
	if (!new_entry)
		return (1);
	idx = env_find_index(*env, name);
	if (idx != -1)
	{
		free((*env)[idx]);
		(*env)[idx] = new_entry;
		return (0);
	}
	return (env_add(env, new_entry));
}

int	env_remove(char **env, const char *name)
{
	int	idx;
	int	i;

	idx = env_find_index(env, name);
	if (idx == -1)
		return (1);
	free(env[idx]);
	i = idx;
	while (env[i + 1])
	{
		env[i] = env[i + 1];
		i++;
	}
	env[i] = NULL;
	return (0);
}

int	builtin_env(char **env)
{
	int	i;

	if (!env)
		return (1);
	i = 0;
	while (env[i])
	{
		if (ft_strchr(env[i], '='))
			printf("%s\n", env[i]);
		i++;
	}
	return (0);
}

void	env_free(char **env)
{
	int	i;

	if (!env)
		return ;
	i = 0;
	while (env[i])
	{
		free(env[i]);
		i++;
	}
	free(env);
}
