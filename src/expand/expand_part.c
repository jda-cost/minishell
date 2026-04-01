/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_part.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:15:37 by jda-cost          #+#    #+#             */
/*   Updated: 2026/03/27 10:15:53 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*char	*expand_arg(char *arg, char **env)
{
	char	*result;
	char	*tmp;
	char	c[2];
	int		i;

	result = ft_strdup("");
	i = 0;
	while (arg && arg[i])
	{
		if (arg[i] == '$' && arg[i + 1] == '?')
		{
			tmp = get_exit_str();
			result = append_str(result, tmp);
			free(tmp);
			i += 2;
		}
		else if (arg[i] == '$'
			&& (ft_isalpha(arg[i + 1]) || arg[i + 1] == '_'))
		{
			i++;
			tmp = collect_var(arg, &i, env);
			result = append_str(result, tmp);
			free(tmp);
		}
		else
		{
			c[0] = arg[i];
			c[1] = '\0';
			result = append_str(result, c);
			i++;
		}
	}
	return (result);
}*/

static char	*expand_dollar_question(char *result, int *i)
{
	char	*tmp;

	tmp = get_exit_str();
	result = append_str(result, tmp);
	free(tmp);
	*i += 2;
	return (result);
}

static char	*expand_dollar_var(char *arg, char **env, char *result, int *i)
{
	char	*tmp;

	(*i)++;
	tmp = collect_var(arg, i, env);
	result = append_str(result, tmp);
	free(tmp);
	return (result);
}

char	*expand_arg(char *arg, char **env)
{
	char	*result;
	char	c[2];
	int		i;

	result = ft_strdup("");
	if (!result)
		return (NULL);
	i = 0;
	while (arg && arg[i])
	{
		if (arg[i] == '$' && arg[i + 1] == '?')
			result = expand_dollar_question(result, &i);
		else if (arg[i] == '$'
			&& (ft_isalpha(arg[i + 1]) || arg[i + 1] == '_'))
			result = expand_dollar_var(arg, env, result, &i);
		else
		{
			c[0] = arg[i];
			c[1] = '\0';
			result = append_str(result, c);
			i++;
		}
	}
	return (result);
}
