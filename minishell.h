/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 11:34:38 by jda-cost          #+#    #+#             */
/*   Updated: 2026/02/26 00:00:00 by jda-cost         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include "libft/libft.h"
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <signal.h>
# include <sys/stat.h>
# include <dirent.h>
# include <string.h>
# include <errno.h>
# include <termios.h>
# include <sys/types.h>
/* NOTA: term.h e curses.h foram removidos propositadamente.
** term.h define a macro 'newline' que conflitua com variáveis locais.
** termios.h é suficiente para a gestão do terminal no minishell. */
# include <sys/wait.h>
# include <readline/readline.h>
# include <readline/history.h>

/* ========== TIPOS ENUMERADOS ========== */

typedef enum e_token_type
{
	T_WORD,
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_REDIR_2_OUT,
	T_REDIR_2_IN
}	t_token_type;

/* ========== ESTRUTURAS ========== */

/*
** t_token: unidade básica do lexer.
** Uma lista ligada onde cada nó é um token (palavra ou operador).
*/
typedef struct s_token
{
	char			*value;
	t_token_type	type;
	struct s_token	*next;
}	t_token;

/*
** t_redir: um redirecionamento associado a um comando.
** ex: > output.txt, < input.txt, >> append.txt, << DELIM
*/
typedef struct s_redir
{
	int				type;
	char			*file;
	struct s_redir	*next;
}	t_redir;

/*
** t_cmd: um comando completo com os seus argumentos e redirecionamentos.
** Lista ligada — cada nó é um comando separado por pipe.
*/
typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	int				in_fd;
	int				out_fd;
	struct s_cmd	*next;
}	t_cmd;

/* ========== VARIÁVEL GLOBAL ========== */
/*
** g_exit_status: guarda o código de saída do último comando executado.
** Necessário para $? e para o exit sem argumentos.
** É a única variável global permitida pelo subject da 42.
*/
extern int	g_exit_status;

int		syntax_pipe_error(t_token *tokens);
int		syntax_redi_error(t_token *tokens);

//Redirecionamneto
int		apply_redirections(t_cmd *cmd);

//quotes
char	*handle_quotes(char *line);
int		check_quotes(char *line);

/* ========== PROTÓTIPOS — LEXER ========== */

void	skip_spaces(char *line, int *i);
int		get_operator_type(char *line, int *i);
char	*extract_word(char *line, int *i);
int		word_len(char *line, int i);
void	add_token(t_token **tokens, char *value, t_token_type type);
t_token	*lexer(char *line);
int		is_operator(char c);

/* ========== PROTÓTIPOS — PARSER ========== */

t_cmd	*new_cmd(void);
void	add_word_to_cmd(t_cmd *cmd, char *word);
void	add_redir_to_cmd(t_cmd *cmd, t_token_type type, char *filename);
t_cmd	*parser(t_token *tokens);

/* ========== PROTÓTIPOS — EXECUTOR ========== */

void	execute_cmd(t_cmd *cmd);
void	execute_pipeline(t_cmd *cmd, char ***env);

/* ========== PROTÓTIPOS — ENV ========== */

char	**env_init(char **envp);
int		env_count(char **env);
int		env_find_index(char **env, const char *name);
char	*env_get(char **env, const char *name);
int		env_set(char ***env, const char *name, const char *value);
int		env_remove(char **env, const char *name);
int		builtin_env(char **env);
void	env_free(char **env);

/* ========== PROTÓTIPOS — BUILTINS ========== */

int		ft_strcmp(const char *s1, const char *s2);
void	builtin_history(void);
int		builtin_echo(char **av);
int		builtin_pwd(void);
int		builtin_cd(char **av, char ***env);
int		builtin_exit(char **av);

/* ========== PROTÓTIPOS — EXPORT / UNSET ========== */

int		builtin_export(char **av, char ***env);
int		builtin_unset(char **av, char **env);

/* ========== PROTÓTIPOS — FREES ========== */

void	free_tokens(t_token *tokens);
void	free_matrix(char **matrix);
void	free_redirs(t_redir *redirs);
void	free_cmds(t_cmd *cmd);

//sinal
void	handle_sigint(int sig);
void	init_sinal(void);
int		count_cmds(t_cmd *cmd);
int		is_builtin(char *name);
int		exec_builtin(t_cmd *cmd, char ***env);

//expansão
void	expand_cmds(t_cmd *cmd, char **env);
char	*append_str(char *res, const char *add);
char	*get_exit_str(void);
char	*collect_var(char *arg, int *i, char **env);

//void	type_token(t_token *tokens, t_cmd *current, t_cmd *head);
char	*expand_arg(char *arg, char **env);
char	*get_target(char **av, char **envp[], char *oldpwd);
void	export_print_sorted(char **env);
void	export_no_value(char ***env, char *name);

#endif
