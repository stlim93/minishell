/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 18:06:57 by cltan             #+#    #+#             */
/*   Updated: 2026/08/12 09:12:23 by cltan            ###   ########.fr       */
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
# include <signal.h>
# include "../libft/libft.h"
# include <readline/readline.h>
# include <readline/history.h>

typedef enum e_token_type
{
	WORD,
	PIPE,
	DIR_IN,
	DIR_OUT,
	DELIMITER,
	APPEND,
}	t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*content;
	int				quote_flag;
	struct s_token	*next;
}	t_token;

typedef struct s_shell
{
	char	**envp;
	int		exit_status;
	t_token	*token;
}	t_shell;

extern int	g_signal;

void	ft_minishell(t_shell *shell);
void	handle_sig(int sig);
void	init_signal(void);
void	init_shell(t_shell *shell, char **envp);
void	ft_arg_error(char **av, char **envp);
void	ft_free_token(t_token *token);
void	ft_add_token(t_token **origin, t_token **current, t_token *new);
t_token	*ft_create_token(t_token_type	type, char *content);
t_token	*ft_lexer(char *input);
int		ft_isoperator(char c);
int		ft_isspace(char c);
int		ft_operator_token(char *input, int i,
			t_token **origin, t_token **current);
int		ft_word_token(char *input, int i, t_token **origin, t_token **current);
char	*ft_process_word(char *input, int *i, int *single);
int		ft_tokenise(char *word, int single,
			t_token **origin, t_token **current);
char	*ft_regular(char *input, int *i);
char	*ft_quote(char *input, int *i);
void	ft_expander(t_token *token, t_shell *shell);
char	*ft_append_char(char *str, char c);
void	ft_expand_word(t_token *token, t_shell *shell);
char	*ft_expand_var(char *result, char *content, int *i, t_shell *shell);
char	*ft_get_var(char *content, int *i);
char	*ft_var_value(char *search, char **envp);
char	*ft_exit_var(char *result, int status);

void	ft_print_token(t_token *token);

#endif