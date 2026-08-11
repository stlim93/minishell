/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 18:06:57 by cltan             #+#    #+#             */
/*   Updated: 2026/08/11 07:00:35 by cltan            ###   ########.fr       */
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

typedef enum	e_token_type
{
	WORD,
	PIPE,
	DIR_IN,
	DIR_OUT,
	DELIMITER,
	APPEND,
}				t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*content;
	struct s_token	*next;
}				t_token;

typedef struct s_shell
{
	char	**envp;
	int		exit_status;
	t_token	*token;
}				t_shell;

extern int	g_signal;

void	handle_sig(int sig);
void	init_signal(void);
void	init_shell(t_shell *shell, char **envp);
void	ft_arg_error(char **av, char **envp);
void	ft_lexer(char *input);

#endif