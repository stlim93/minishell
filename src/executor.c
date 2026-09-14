/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: steve <steve@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 11:56:10 by stelim            #+#    #+#             */
/*   Updated: 2026/09/14 23:52:26 by steve            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_exec_child(t_cmd *cmds, int in, int out, t_shell *shell)
{
	char	*path;

	ft_join_children(in, out);
	ft_redirect(cmds);
	if (cmds->argc == 0)
		exit(0);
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

static int	ft_fork_child(t_cmd *cmds, int in, int out, t_shell *shell)
{
	pid_t	pid;

	pid = fork();
	if (pid == 0)
		ft_exec_child(cmds, in, out, shell);
	return (pid);
}


int	ft_fork_loop(t_cmd * cmds, pid_t *pids, int fd_in, t_shell *shell)
{
	int	fd[2];

	if (cmds->next)
		pipe(fd);
	if (cmds->next)
		*pids = ft_fork_child(cmds, fd_in, fd[1], shell);
	else
		*pids = ft_fork_child(cmds, fd_in, STDOUT_FILENO, shell);
	if (fd_in != STDIN_FILENO)
		close(fd_in);
	if (cmds->next)
	{
		close(fd[1]);
		return (fd[0]);
	}
	return (STDIN_FILENO);
}

static pid_t	*ft_fork(t_cmd *cmds, t_shell *shell, int n)
{
	pid_t	*pids;
	int		fd_in;
	int		pos;

	pids = malloc(sizeof(pid_t) * n);
	fd_in = STDIN_FILENO;
	pos = 0;
	while (cmds)
	{
		fd_in = ft_fork_loop(cmds, &(pids[pos]), fd_in, shell);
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

	if (!cmds->next && ft_builtin(cmds))
	{
		shell->exit_status = ft_run_builtin(cmds, shell);
		return ;
	}
	n_cmds = ft_cnt_cmds(cmds);
	pids = ft_fork(cmds, shell, n_cmds);
	shell->exit_status = ft_wait_children(pids, n_cmds);
	free(pids);
	return ;
}
