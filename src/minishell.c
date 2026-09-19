/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 19:31:07 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 15:08:13 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_process(t_shell *shell, char *input)
{
	t_cmd	*cmds;

	shell->token = ft_lexer(input, shell);
	if (!shell->token)
		return ;
	cmds = parse_pipeline(shell->token);
	ft_free_token(shell->token);
	shell->token = NULL;
	if (cmds)
	{
		shell->cmds = cmds;
		ft_expander(cmds, shell);
		ft_execute(cmds, shell);
		ft_free_cmds(cmds);
		shell->cmds = NULL;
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
	ft_free_env(&shell);
	return (0);
}
