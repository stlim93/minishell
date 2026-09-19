/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cmd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 08:45:57 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 17:02:13 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_pwd(void)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		return (1);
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

	if (cmd->argc > 2)
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		return (1);
	}
	if (cmd->argc == 1)
		code = shell->exit_status;
	else if (ft_isnumeric(cmd->argv[1]))
		code = ft_atoi(cmd->argv[1]);
	else
	{
		ft_putstr_fd("minishell: exit: numeric argument required\n", 2);
		code = 2;
	}
	ft_free_all(shell->cmds, shell);
	exit(code);
}

int	ft_echo(t_cmd *cmd)
{
	int	i;
	int	nl;

	nl = 1;
	i = 1;
	while (cmd->argv[i] && ft_strncmp(cmd->argv[i], "-n", 3) == 0)
	{
		nl = 0;
		i++;
	}
	while (cmd->argv[i])
	{
		ft_putstr_fd(cmd->argv[i], 1);
		if (cmd->argv[i + 1])
			ft_putstr_fd(" ", 1);
		i++;
	}
	if (nl)
		ft_putstr_fd("\n", 1);
	return (0);
}

int	ft_cd(t_cmd *cmd, t_shell *shell)
{
	char	*path;
	char	*old_pwd;
	char	*new_pwd;

	if (cmd->argc > 2)
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (1);
	}
	if (cmd->argc == 1)
		path = ft_home_value("HOME", shell->envp);
	else
		path = cmd->argv[1];
	if (!path)
		return (ft_putstr_fd("minishell: cd: HOME not set\n", 2), 1);
	old_pwd = getcwd(NULL, 0);
	if (chdir(path) == -1)
	{
		perror("minishell: cd");
		free(old_pwd);
		return (1);
	}
	new_pwd = getcwd(NULL, 0);
	ft_update_env(shell->envp, "OLDPWD=", old_pwd);
	ft_update_env(shell->envp, "PWD=", new_pwd);
	free(old_pwd);
	free(new_pwd);
	return (0);
}
