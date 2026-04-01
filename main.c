/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 13:09:06 by jda-cost          #+#    #+#             */
/*   Updated: 2026/02/26 00:00:00 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_exit_status = 0;

static int	init_main(char **envp, char ***env, int *pids)
{
	rl_catch_signals = 0;
	pids[0] = dup(STDIN_FILENO);
	pids[1] = dup(STDOUT_FILENO);
	init_sinal();
	*env = env_init(envp);
	if (!(*env))
	{
		ft_putstr_fd("minishell: failed to initialize environment\n", 2);
		return (1);
	}
	return (0);
}

static void	process_line(char *line, char ***env)
{
	t_token	*tokens;
	t_cmd	*cmds;

	if (check_quotes(line))
	{
		printf("minishell: syntax error: unclosed quote\n");
		g_exit_status = 2;
		free(line);
		return ;
	}
	tokens = lexer(line);
	if (!tokens)
		return (free(line), (void)0);
	if (syntax_pipe_error(tokens) || syntax_redi_error(tokens))
		return (free_tokens(tokens), free(line), (void)0);
	cmds = parser(tokens);
	free_tokens(tokens);
	if (!cmds)
		return (free(line), (void)0);
	expand_cmds(cmds, *env);
	if (apply_redirections(cmds))
		return (perror("Minishell: "), free_cmds(cmds), free(line));
	execute_pipeline(cmds, env);
	free_cmds(cmds);
	free(line);
}

int	main(int argc, char **argv, char **envp)
{
	char	*line;
	char	**env;
	int		pids[2];

	(void)argc;
	(void)argv;
	if (init_main(envp, &env, pids))
		return (1);
	while (1)
	{
		dup2(pids[0], STDIN_FILENO);
		dup2(pids[1], STDOUT_FILENO);
		line = readline("minishell$ ");
		if (!line)
		{
			printf("exit\n");
			break ;
		}
		if (*line)
			add_history(line);
		process_line(line, &env);
	}
	env_free(env);
	return (g_exit_status);
}
