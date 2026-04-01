/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_part.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 13:51:47 by jda-cost          #+#    #+#             */
/*   Updated: 2026/03/24 13:51:49 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	builtin_history(void)
{
	HIST_ENTRY	**list;
	int			i;

	i = 0;
	list = history_list();
	if (list)
	{
		while (list[i])
		{
			printf(" %d  %s\n", i + 1, list[i]->line);
			i++;
		}
	}
}

static int	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

char	*get_target(char **av, char **envp[], char *oldpwd)
{
	char	*target;

	if (!av[1] || ft_strcmp(av[1], "~") == 0)
	{
		target = env_get(*envp, "HOME");
		if (!target)
			return (ft_putstr_fd("cd: HOME not set\n", 2),
				free(oldpwd), NULL);
	}
	else if (ft_strcmp(av[1], "-") == 0)
	{
		target = env_get(*envp, "OLDPWD");
		if (!target)
			return (ft_putstr_fd("cd: OLDPWD not set\n", 2),
				free(oldpwd), NULL);
		printf("%s\n", target);
	}
	else
		target = av[1];
	return (target);
}

int	builtin_exit(char **av)
{
	int	status;

	printf("exit\n");
	if (!av[1])
		exit(0);
	if (!is_numeric(av[1]))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(av[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		exit(2);
	}
	if (av[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		return (1);
	}
	status = ft_atoi(av[1]);
	exit(status);
}
