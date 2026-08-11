/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 19:31:07 by cltan             #+#    #+#             */
/*   Updated: 2026/08/11 09:08:04 by cltan            ###   ########.fr       */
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
		if (ft_strncmp(input, "exit", 4) == 0)
		{
			free(input);
			break ;
		}
		if (*input)
			add_history(input);
		shell.token = ft_lexer(input);
		ft_print_token(shell.token);
		ft_free_token(shell.token);
		shell.token = NULL;
		free(input);
	}
	rl_clear_history();
	return (0);
}
