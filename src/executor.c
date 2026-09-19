/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 11:56:10 by stelim            #+#    #+#             */
/*   Updated: 2026/09/17 06:27:45 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_exec_child(t_cmd *cmds, int *fd, t_shell *shell)
{
	int		exit_code;

	free(shell->pids);
	shell->pids = NULL;
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	ft_join_children(fd);
	ft_redirect(cmds, shell);
	if (cmds->argc == 0)
	{
		ft_free_all(shell->cmds, shell);
		exit(0);
	}
	if (ft_builtin(cmds))
	{
		exit_code = ft_run_builtin(cmds, shell);
		ft_free_all(shell->cmds, shell);
		exit(exit_code);
	}
	else
	{
		exit_code = ft_exec_path(cmds, shell);
		ft_free_all(shell->cmds, shell);
		exit(exit_code);
	}
}

int	ft_fork_child(t_cmd *cmds, int *fd, t_shell *shell)
{
	pid_t	pid;

	pid = fork();
	if (pid == 0)
		ft_exec_child(cmds, fd, shell);
	return (pid);
}

static pid_t	*ft_fork(t_cmd *cmds, t_shell *shell, int n)
{
	pid_t	*pids;
	int		fd_in;
	int		pos;

	pids = malloc(sizeof(pid_t) * n);
	fd_in = STDIN_FILENO;
	pos = 0;
	shell->pids = pids;
	while (cmds)
	{
		fd_in = ft_fork_loop(cmds, &(pids[pos]), fd_in, shell);
		if (fd_in < 0)
			break ;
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

	if (cmds->argc == 0 && !cmds->next)
	{
		shell->exit_status = 0;
		return ;
	}
	if (!cmds->next && ft_builtin(cmds))
	{
		ft_exec_builtin(cmds, shell);
		return ;
	}
	n_cmds = ft_cnt_cmds(cmds);
	pids = ft_fork(cmds, shell, n_cmds);
	shell->exit_status = ft_wait_children(pids, n_cmds);
	free(pids);
	pids = NULL;
	return ;
}
