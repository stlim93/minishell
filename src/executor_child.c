/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_child.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 06:25:05 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 21:25:36 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_exec_error(char *bin, int status)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(bin, 2);
	if (status == 2)
	{
		ft_putstr_fd(": Is a directory\n", 2);
		return (126);
	}
	if (status == 3)
	{
		ft_putstr_fd(": Permission denied\n", 2);
		return (126);
	}
	if (ft_strchr(bin, '/'))
		ft_putstr_fd(": No such file or directory\n", 2);
	else
		ft_putstr_fd(": command not found\n", 2);
	return (127);
}

int	ft_exec_path(t_cmd *cmds, t_shell *shell)
{
	char	*path;
	int		status;

	if (ft_strchr(cmds->argv[0], '/'))
	{
		status = ft_check_executable(cmds->argv[0]);
		if (status != 0)
			return (ft_exec_error(cmds->argv[0], status));
		path = ft_strdup(cmds->argv[0]);
		execve(path, cmds->argv, shell->envp);
		free(path);
		perror("minishell: execve");
		return (126);
	}
	path = ft_find_executable(cmds->argv[0], shell);
	if (!path)
		return (ft_exec_error(cmds->argv[0], 1));
	execve(path, cmds->argv, shell->envp);
	free(path);
	path = NULL;
	perror("minishell: execve");
	return (126);
}
