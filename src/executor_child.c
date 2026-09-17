/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_child.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 06:25:05 by cltan             #+#    #+#             */
/*   Updated: 2026/09/17 06:29:55 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_exec_path(t_cmd *cmds, t_shell *shell)
{
	char	*path;

	path = ft_find_executable(cmds->argv[0], shell);
	if (!path)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmds->argv[0], 2);
		ft_putstr_fd(": command not found\n", 2);
		ft_free_all(cmds, shell);
		return (127);
	}
	execve(path, cmds->argv, shell->envp);
	free(path);
	path = NULL;
	perror("minishell: execve");
	return (126);
}
