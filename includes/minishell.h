/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 18:06:57 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 21:26:04 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <fcntl.h>
# include <sys/types.h>
# include <sys/stat.h>
# include <signal.h>
# include "../libft/libft.h"
# include <readline/readline.h>
# include <readline/history.h>

//  Define token enumeration
typedef enum e_token_type
{
	WORD,
	PIPE,
	DIR_IN,
	DIR_OUT,
	DELIMITER,
	APPEND,
}	t_token_type;

// Token structure. Linked list
typedef struct s_token
{
	t_token_type	type;
	char			*content;
	int				quote_flag;
	struct s_token	*next;
}	t_token;

// Parser: Redirection
typedef struct s_redir
{
	t_token_type	type;
	char			*target;
	struct s_redir	*next;
}	t_redir;

// Parser: Command struct
typedef struct s_cmd
{
	char			**argv;	// raw until expansion runs, final after
	int				argc;
	int				*quote_flag;
	t_redir			*redirs;
	struct s_cmd	*next;	// next command in the pipeline
}	t_cmd;

// Parser:
typedef struct s_parser
{
	t_token		*cur;	// current node in the token linked list
	int			error;
}	t_parser;

typedef struct s_shell
{
	char			**envp;
	int				exit_status;
	t_token			*token;
	pid_t			*pids;
	struct s_cmd	*cmds;
}	t_shell;

typedef struct s_lexer
{
	char	*input;
	t_shell	*shell;
	t_token	*origin;
	t_token	*current;
	int		i;
}	t_lexer;

extern int	g_signal;

// minishell.c
void	ft_minishell(t_shell *shell);
void	ft_process(t_shell *shell, char *input);
void	ft_arg_error(char **av, char **envp);

// signal.c
void	handle_sig(int sig);
void	init_signal(void);

// init.c
void	init_shell(t_shell *shell, char **envp);

// free.c
void	ft_free_all(t_cmd *cmds, t_shell *shell);

// free_utils.c
void	ft_free_token(t_token *token);
void	ft_free_cmds(t_cmd *cmds);
void	ft_free_argv(int argc, char **argv);
void	ft_free_redir(t_redir *redir);
void	ft_free_env(t_shell *shell);

// lexer.c
t_token	*ft_lexer(char *input, t_shell *shell);
t_token	*create_token(t_token_type	type, char *content);
t_token	*ft_lexer(char *input, t_shell *shell);
void	ft_operator_token(t_lexer *lexer);
void	add_token(t_token **origin, t_token **current, t_token *new);

//lexer_word.c
int		ft_word_token(t_lexer *lexer);
char	*ft_quote(char *input, int *i);
char	*ft_regular(char *input, int *i);
char	*ft_process_word(t_lexer *lexer);
int		ft_tokenise(char *word, int single,
			t_token **origin, t_token **current);

// expander.c
void	ft_expander(t_cmd *cmd, t_shell *shell);
char	*ft_get_var(char *content, int *i);
char	*ft_exit_var(char *result, int status);
char	*ft_expand_word(char *string, t_shell *shell);
char	*ft_expand_var(char *result, char *content, int *i, t_shell *shell);

// expander_utils.c
char	*ft_append_char(char *str, char *appendage);
char	*ft_var_value(char *search, char **envp);
void	ft_expand_cmd_redirs(t_cmd *cmd, t_shell *shell);
char	*ft_append_var(char *result, char *content, int *i, char **envp);

// parser_utils.c
void	next_token(t_parser *p);
void	cmd_add_arg(t_cmd *cmd, char *raw_word, int quote_flag);
void	cmd_add_redir(t_cmd *cmd, t_redir *r);
t_redir	*new_redir(t_token_type type, char *target);

// parser.c
int		parse_redir(t_parser *p, t_cmd *cmd);
int		ft_is_redir(t_token_type type);
t_cmd	*parse_command(t_parser *p);
t_cmd	*parse_pipe_tail(t_parser *p, t_cmd *tail);
t_cmd	*parse_pipeline(t_token *tokens);

// utils.c
int		ft_isoperator(char c);
int		ft_isspace(char c);
int		ft_isnumeric(char *s);
void	*ft_realloc(void *ptr, size_t old_size, size_t new_size);

// executor.c
void	ft_execute(t_cmd *cmds, t_shell *shell);
int		ft_fork_child(t_cmd *cmds, int *fd, t_shell *shell);

// executor_utils.c
int		ft_cnt_cmds(t_cmd *cmds);
void	ft_join_children(int *fd);
int		ft_open_input_file(char *target);
int		ft_open_output_file(char *target, int extra_flags);
int		ft_fork_loop(t_cmd *cmds, pid_t *pids, int fd_in, t_shell *shell);

// executor_finder.c
int		ft_check_executable(char *path);
char	*ft_find_executable(char *bin, t_shell *shell);
void	ft_free_paths(char **strings);
char	*ft_return_path(char **paths, char *bin);

// executor_child.c
int		ft_exec_path(t_cmd *cmds, t_shell *shell);

// executor_redir.c
void	ft_redirect(t_cmd *cmds, t_shell *shell);

//builtin.c
int		ft_builtin(t_cmd *cmd);
int		ft_run_builtin(t_cmd *cmd, t_shell *shell);
void	ft_exec_builtin(t_cmd *cmds, t_shell *shell);

//builtin_cmd.c
int		ft_pwd(void);
int		ft_env(char **envp);
int		ft_exit(t_cmd *cmd, t_shell *shell);
int		ft_echo(t_cmd *cmd);
int		ft_cd(t_cmd *cmd, t_shell *shell);

//builtin_cmd_2.c
int		ft_unset(t_cmd *cmd, t_shell *shell);
int		ft_export(t_cmd *cmd, t_shell *shell);
void	ft_set_env(char *arg, t_shell *shell);

//builtin_utils.c
void	ft_update_env(char **envp, char *key, char *value);
char	*ft_home_value(char *home, char **envp);
int		ft_var_exists(char **envp, char *key);
void	ft_add_env(t_shell *shell, char *key, char *value);
void	ft_remove_env(char *arg, t_shell *shell);

int		ft_update_pwd(t_shell *shell, char *old_pwd);

#endif