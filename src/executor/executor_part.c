/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_part.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 09:45:06 by jda-cost          #+#    #+#             */
/*   Updated: 2026/03/27 09:46:04 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exec_child(t_cmd *cmd, char ***env, int prev_fd, int *pipe_fd)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (prev_fd != -1)
	{
		dup2(prev_fd, STDIN_FILENO);
		close(prev_fd);
	}
	if (cmd->next)
	{
		close(pipe_fd[0]);
		dup2(pipe_fd[1], STDOUT_FILENO);
		close(pipe_fd[1]);
	}
	if (is_builtin(cmd->argv[0]))
		exit(exec_builtin(cmd, env));
	execvp(cmd->argv[0], cmd->argv);
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(strerror(errno), 2);
	ft_putchar_fd('\n', 2);
	exit(127);
}

static void	handle_parent(int *prev_fd, int *pipe_fd, t_cmd *cmd)
{
	if (*prev_fd != -1)
		close(*prev_fd);
	if (cmd->next)
	{
		close(pipe_fd[1]);
		*prev_fd = pipe_fd[0];
	}
}

static void	wait_all(pid_t last_pid)
{
	pid_t	wpid;
	int		status;

	wpid = wait(&status);
	while (wpid > 0)
	{
		if (wpid == last_pid)
		{
			if (WIFEXITED(status))
				g_exit_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				g_exit_status = 128 + WTERMSIG(status);
		}
		wpid = wait(&status);
	}
}

static void	fork_pipeline_loop(t_cmd *cmds, char ***env, pid_t *last_pid)
{
	t_cmd	*cmd;
	int		pipe_fd[2];
	int		prev_fd;
	pid_t	pid;

	cmd = cmds;
	prev_fd = -1;
	*last_pid = -1;
	while (cmd)
	{
		if (cmd->next && pipe(pipe_fd) == -1)
			return ((void)perror("pipe"));
		pid = fork();
		if (pid < 0)
			return ((void)perror("fork"));
		if (pid == 0)
			exec_child(cmd, env, prev_fd, pipe_fd);
		handle_parent(&prev_fd, pipe_fd, cmd);
		*last_pid = pid;
		cmd = cmd->next;
	}
}

void	execute_pipeline(t_cmd *cmds, char ***env)
{
	pid_t	last_pid;

	if (!cmds || !cmds->argv || !cmds->argv[0])
		return ;
	if (count_cmds(cmds) == 1 && is_builtin(cmds->argv[0]))
	{
		g_exit_status = exec_builtin(cmds, env);
		return ;
	}
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	fork_pipeline_loop(cmds, env, &last_pid);
	wait_all(last_pid);
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, SIG_IGN);
}
