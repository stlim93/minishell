/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 19:31:07 by cltan             #+#    #+#             */
/*   Updated: 2026/09/16 17:14:54 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_process(t_shell *shell, char *input)
{
	t_cmd	*cmds;

	shell->token = ft_lexer(input);
	if (!shell->token)
		return ;
	cmds = parse_pipeline(shell->token);
	ft_free_token(shell->token);
	shell->token = NULL;
	if (cmds)
	{
		ft_expander(cmds, shell);
		ft_execute(cmds, shell);
		ft_free_cmds(cmds);
	}
}

void	ft_minishell(t_shell *shell)
{
	char	*input;

	while (1)
	{
		input = readline("minishell$ ");
		if (!input)
			break ;
		if (g_signal == SIGINT)
		{
			g_signal = 0;
			shell->exit_status = 130;
			free(input);
			continue ;
		}
		if (*input)
			add_history(input);
		ft_process(shell, input);
		free(input);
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
	return (0);
}
