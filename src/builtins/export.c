/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dquissan <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 20:45:22 by dquissan          #+#    #+#             */
/*   Updated: 2026/02/26 00:00:00 by dquissan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_valid_identifier(const char *name)
{
	int	i;

	if (!name || !name[0])
		return (0);
	if (!ft_isalpha(name[0]) && name[0] != '_')
		return (0);
	i = 1;
	while (name[i])
	{
		if (!ft_isalnum(name[i]) && name[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

/*static void	export_print_sorted(char **env)
{
	int		count;
	char	**sorted;
	int		i;
	int		j;
	char	*tmp;
	char	*eq;

	count = env_count(env);
	sorted = malloc(sizeof(char *) * (count + 1));
	if (!sorted)
		return ;
	i = 0;
	while (i <= count)
	{
		sorted[i] = env[i];
		i++;
	}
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
		{
			printf("declare -x %s\n", sorted[i]);
		}
		i++;
	}
	free(sorted);
}*/

/*int	builtin_export(char **av, char ***env)
{
	int		i;
	int		ret;
	char	*eq;
	char	*name;
	char	*value;

	if (!av[1])
	{
		export_print_sorted(*env);
		return (0);
	}
	ret = 0;
	i = 1;
	while (av[i])
	{
		eq = ft_strchr(av[i], '=');
		if (eq)
		{
			name = ft_substr(av[i], 0, eq - av[i]);
			if (!is_valid_identifier(name))
			{
				ft_putstr_fd("minishell: export: `", 2);
				ft_putstr_fd(av[i], 2);
				ft_putstr_fd("': not a valid identifier\n", 2);
				free(name);
				ret = 1;
				i++;
				continue ;
			}
			value = ft_strdup(eq + 1);
			env_set(env, name, value);
			free(name);
			free(value);
		}
		else
		{
			if (!is_valid_identifier(av[i]))
			{
				ft_putstr_fd("minishell: export: `", 2);
				ft_putstr_fd(av[i], 2);
				ft_putstr_fd("': not a valid identifier\n", 2);
				ret = 1;
				i++;
				continue ;
			}
			export_no_value(env, av[i]);
		}
		i++;
	}
	return (ret);
}*/

int	print_export_error(char *arg)
{
	ft_putstr_fd("minishell: export: `", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
	return (1);
}

static int	handle_export_with_value(char *arg, char ***env)
{
	char	*eq;
	char	*name;
	char	*value;

	eq = ft_strchr(arg, '=');
	name = ft_substr(arg, 0, eq - arg);
	if (!is_valid_identifier(name))
	{
		free(name);
		return (print_export_error(arg));
	}
	value = ft_strdup(eq + 1);
	env_set(env, name, value);
	free(name);
	free(value);
	return (0);
}

static int	handle_export_no_value(char *arg, char ***env)
{
	if (!is_valid_identifier(arg))
		return (print_export_error(arg));
	export_no_value(env, arg);
	return (0);
}

int	builtin_export(char **av, char ***env)
{
	int	i;
	int	ret;

	if (!av[1])
		return (export_print_sorted(*env), 0);
	ret = 0;
	i = 1;
	while (av[i])
	{
		if (ft_strchr(av[i], '='))
			ret |= handle_export_with_value(av[i], env);
		else
			ret |= handle_export_no_value(av[i], env);
		i++;
	}
	return (ret);
}
