/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_part.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 14:22:21 by jda-cost          #+#    #+#             */
/*   Updated: 2026/03/24 14:22:24 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	export_no_value(char ***env, char *name)
{
	int		count;
	char	**new_env;
	int		k;

	if (env_find_index(*env, name) != -1)
		return ;
	count = env_count(*env);
	new_env = malloc(sizeof(char *) * (count + 2));
	if (!new_env)
		return ;
	k = 0;
	while (k < count)
	{
		new_env[k] = (*env)[k];
		k++;
	}
	new_env[count] = ft_strdup(name);
	new_env[count + 1] = NULL;
	free(*env);
	*env = new_env;
}

static char	**copy_env(char **env, int count)
{
	char	**sorted;
	int		i;

	sorted = malloc(sizeof(char *) * (count + 1));
	if (!sorted)
		return (NULL);
	i = 0;
	while (i <= count)
	{
		sorted[i] = env[i];
		i++;
	}
	return (sorted);
}

static void	sort_env(char **sorted, int count)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - 1 - i)
		{
			if (ft_strcmp(sorted[j], sorted[j + 1]) > 0)
			{
				tmp = sorted[j];
				sorted[j] = sorted[j + 1];
				sorted[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

static void	print_env(char **sorted)
{
	int		i;
	char	*eq;

	i = 0;
	while (sorted[i])
	{
		eq = ft_strchr(sorted[i], '=');
		if (eq)
		{
			*eq = '\0';
			printf("declare -x %s=\"%s\"\n", sorted[i], eq + 1);
			*eq = '=';
		}
		else
			printf("declare -x %s\n", sorted[i]);
		i++;
	}
}

void	export_print_sorted(char **env)
{
	int		count;
	char	**sorted;

	count = env_count(env);
	sorted = copy_env(env, count);
	if (!sorted)
		return ;
	sort_env(sorted, count);
	print_env(sorted);
	free(sorted);
}
