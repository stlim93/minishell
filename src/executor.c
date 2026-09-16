/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 11:56:10 by stelim            #+#    #+#             */
/*   Updated: 2026/09/16 20:32:32 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

// void	ft_exec_child(t_cmd *cmds, int in, int out, t_shell *shell)
void	ft_exec_child(t_cmd *cmds, int *fd, t_shell *shell, pid_t *pid)
{
	char	*path;

	free(pid);
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	ft_join_children(fd[0], fd[1]);
	ft_redirect(cmds);
	if (cmds->argc == 0)
		exit(0);
	if (ft_builtin(cmds))
	{
		ft_run_builtin(cmds, shell);
		ft_free_all(cmds, shell);
		exit(127);
	}
	else
	{
		path = ft_find_executable(cmds->argv[0], shell);
		if (!path)
		{
			printf("minishell: %s: command not found\n", cmds->argv[0]);
			ft_free_all(cmds, shell);
			exit(127);
		}
		execve(path, cmds->argv, shell->envp);
		free(path);
		path = NULL;
		perror("minishell: execve");
		exit(126);
	}
}

// int	ft_fork_child(t_cmd *cmds, int in, int out, t_shell *shell)
int	ft_fork_child(t_cmd *cmds, int *fd, t_shell *shell, pid_t *pids)
{
	pid_t	pid;

	pid = fork();
	if (pid == 0)
		ft_exec_child(cmds, fd, shell, pids);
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

	if (!cmds->next && ft_strncmp(cmds->argv[0], "exit", 5) == 0)
	{
		shell->exit_status = ft_exit(cmds, shell);
		return ;
	}
	n_cmds = ft_cnt_cmds(cmds);
	pids = ft_fork(cmds, shell, n_cmds);
	shell->exit_status = ft_wait_children(pids, n_cmds);
	free(pids);
	return ;
}
