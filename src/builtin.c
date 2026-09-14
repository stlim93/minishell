/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 04:28:36 by cltan             #+#    #+#             */
/*   Updated: 2026/09/14 08:39:58 by cltan            ###   ########.fr       */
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
	// if (ft_strncmp(cmd->argv[0], "echo", 5) == 0)
	// 	return (ft_echo(cmd));
	// if (ft_strncmp(cmd->argv[0], "cd", 3) == 0)
	// 	return (ft_cd(cmd, shell));
	return (0);
}

int	ft_pwd(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		return (0);
	ft_putstr_fd(cwd, 1);
	ft_putstr_fd("\n", 1);
	free(cwd);
	return (0);
}

int	ft_env(char **envp)
{
	int	i;

	i = 0;
	while (envp[i])
	{
		ft_putstr_fd(envp[i], 1);
		ft_putstr_fd("\n", 1);
		i++;
	}
	return (0);
}

int	ft_exit(t_cmd *cmd, t_shell *shell)
{
	int	code;

	if (cmd->argc == 1)
		exit(shell->exit_status);
	if (cmd->argc > 2)
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		return (1);
	}
	if (ft_isnumeric(cmd->argv[1]))
	{
		code = ft_atoi(cmd->argv[1]);
		exit(code);
	}
	else
	{
		ft_putstr_fd("minishell: exit: numeric argument required\n", 2);
		exit(255);
	}
}