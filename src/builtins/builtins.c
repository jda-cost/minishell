/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 14:07:21 by jda-cost          #+#    #+#             */
/*   Updated: 2026/02/19 14:17:13 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_flags_n(char **av, int *i)
{
	int	newline;
	int	j;

	newline = 1;
	*i = 1;
	while (av[*i] && av[*i][0] == '-' && av[*i][1] == 'n')
	{
		j = 1;
		while (av[*i][j] == 'n')
			j++;
		if (av[*i][j] != '\0')
			break ;
		newline = 0;
		(*i)++;
	}
	return (newline);
}

int	builtin_echo(char **av)
{
	int	i;
	int	newline;

	newline = parse_flags_n(av, &i);
	while (av[i])
	{
		ft_putstr_fd(av[i], 1);
		if (av[i + 1])
			ft_putchar_fd(' ', 1);
		i++;
	}
	if (newline)
		ft_putchar_fd('\n', 1);
	return (0);
}

int	builtin_pwd(void)
{
	char	cwd[4096];

	if (getcwd(cwd, sizeof(cwd)) == NULL)
	{
		perror("pwd");
		return (1);
	}
	printf("%s\n", cwd);
	return (0);
}

static int	change_directory(char *target, char *oldpwd)
{
	if (chdir(target) != 0)
	{
		ft_putstr_fd("cd: ", 2);
		ft_putstr_fd(target, 2);
		ft_putstr_fd(": ", 2);
		ft_putstr_fd(strerror(errno), 2);
		ft_putchar_fd('\n', 2);
		free(oldpwd);
		return (1);
	}
	return (0);
}

int	builtin_cd(char **av, char **envp[])
{
	char	*target;
	char	cwd[4096];
	char	*oldpwd;

	oldpwd = NULL;
	if (getcwd(cwd, sizeof(cwd)))
		oldpwd = ft_strdup(cwd);
	target = get_target(av, envp, oldpwd);
	if (!target)
		return (1);
	if (change_directory(target, oldpwd))
		return (1);
	if (oldpwd)
	{
		env_set(envp, "OLDPWD", oldpwd);
		free(oldpwd);
	}
	if (getcwd(cwd, sizeof(cwd)))
		env_set(envp, "PWD", cwd);
	(void)envp;
	return (0);
}
