/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 11:56:10 by stelim            #+#    #+#             */
/*   Updated: 2026/09/13 14:00:21 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int	ft_cnt_cmds(t_cmd *cmds)
{
	int		n;

	n = 0;
	while (cmds)
	{
		n++;
		cmds = cmds->next;
	}
	return (n);
}

static void	ft_exec_child(t_cmd *cmds, t_shell *shell)
{
	char	*path;

	path = ft_find_executable(cmds->argv[0], shell);
	if (!path)
	{
		fprintf(stderr, "minishell: %s: command not found\n", cmds->argv[0]);
		exit(127);
	}
	execve(path, cmds->argv, shell->envp);
	perror("minishell: execve");
	exit(126);
}

static pid_t	*ft_fork(t_cmd *cmds, t_shell *shell, int n)
{
	pid_t	*pids;
	int		pos;

	pids = malloc(sizeof(pid_t) * n);
	pos = 0;
	while (cmds)
	{
		pids[pos] = fork();
		if (pids[pos] == 0)
			ft_exec_child(cmds, shell);
		cmds = cmds->next;
		pos++;
	}
	return (pids);
}

static int	ft_wait_children(pid_t *pids, int n)
{
	int	status;
	int	i;
	int	last_status;

	i = 0;
	last_status = 0;
	while (i < n)
	{
		waitpid(pids[i], &status, 0);
		if (i == n - 1)
		{
			if (WIFEXITED(status))
				last_status = WEXITSTATUS(status);
			else
				last_status = 128 + WTERMSIG(status);
		}
		i++;
	}
	return (last_status);
}

void	ft_execute(t_cmd *cmds, t_shell *shell)
{
	int		n_cmds;
	pid_t	*pids;

	n_cmds = ft_cnt_cmds(cmds);
	pids = ft_fork(cmds, shell, n_cmds);
	shell->exit_status = ft_wait_children(pids, n_cmds);
	free(pids);
	return ;
}
