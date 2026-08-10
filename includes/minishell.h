/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 18:06:57 by cltan             #+#    #+#             */
/*   Updated: 2026/08/10 20:27:29 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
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

void	handle_sig(int sig);
void	ft_arg_error(char **av, char **envp);
void	ft_lexer(char *input, char **envp);

#endif