/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 19:31:07 by cltan             #+#    #+#             */
/*   Updated: 2026/08/11 06:57:23 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	main(int ac, char **av, char **envp)
{
	t_shell				shell;
	char				*input;

	if (ac != 1)
		ft_arg_error(av, envp);
	init_signal();
	init_shell(&shell, envp);
	while (1)
	{
		input = readline("minishell$ ");
		if (!input)
			break ;
		if (*input)
			add_history(input);
		shell.tokens = ft_lexer(input);
		free(input);
	}
	rl_clear_history();
	return (0);
}
