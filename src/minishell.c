/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 19:31:07 by cltan             #+#    #+#             */
/*   Updated: 2026/09/12 23:18:13 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_minishell(t_shell *shell)
{
	char	*input;
	t_cmd	*cmds;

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
		shell->token = ft_lexer(input);
		free(input);
		if (!shell->token)
			continue ;
		cmds = parse_pipeline(shell->token);
		// expand_pipeline(cmds);
		ft_expander(cmds, shell);
		ft_print_token(shell->token);
		ft_free_token(shell->token);
		shell->token = NULL;
		// return (execute_pipeline(cmds, envp));
	}
}

int	main(int ac, char **av, char **envp)
{
	t_shell	shell;

	if (ac != 1)
		ft_arg_error(av, envp);
	init_signal();
	init_shell(&shell, envp);
	ft_minishell(&shell);
	// rl_clear_history();
	clear_history();
	return (0);
}
