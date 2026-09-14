/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 04:28:36 by cltan             #+#    #+#             */
/*   Updated: 2026/09/14 13:35:25 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_builtin(t_cmd *cmd)
{
	if (ft_strncmp(cmd->argv[0], "pwd", 4) == 0)
		return (1);
	if (ft_strncmp(cmd->argv[0], "env", 4) == 0)
		return (1);
	if (ft_strncmp(cmd->argv[0], "exit", 5) == 0)
		return (1);
	if (ft_strncmp(cmd->argv[0], "echo", 5) == 0)
		return (1);
	if (ft_strncmp(cmd->argv[0], "cd", 3) == 0)
		return (1);
	if (ft_strncmp(cmd->argv[0], "export", 7) == 0)
		return (1);
	if (ft_strncmp(cmd->argv[0], "unset", 6) == 0)
		return (1);
	return (0);
}

int	ft_run_builtin(t_cmd *cmd, t_shell *shell)
{
	if (ft_strncmp(cmd->argv[0], "pwd", 4) == 0)
		return (ft_pwd());
	if (ft_strncmp(cmd->argv[0], "env", 4) == 0)
		return (ft_env(shell->envp));
	if (ft_strncmp(cmd->argv[0], "exit", 5) == 0)
		return (ft_exit(cmd, shell));
	if (ft_strncmp(cmd->argv[0], "echo", 5) == 0)
		return (ft_echo(cmd));
	if (ft_strncmp(cmd->argv[0], "cd", 3) == 0)
		return (ft_cd(cmd, shell));
	if (ft_strncmp(cmd->argv[0], "unset", 6) == 0)
		return (ft_unset(cmd, shell));
	if (ft_strncmp(cmd->argv[0], "export", 7) == 0)
		return (ft_export(cmd, shell));
	if (ft_strncmp(cmd->argv[0], "unset", 6) == 0)
		return (ft_unset(cmd, shell));
	return (0);
}
