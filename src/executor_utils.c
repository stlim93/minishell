/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 23:11:33 by stelim            #+#    #+#             */
/*   Updated: 2026/09/14 23:11:33 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_cnt_cmds(t_cmd *cmds)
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

void	ft_join_children(int input_fd, int output_fd)
{
	if (input_fd != STDIN_FILENO)
	{
		dup2(input_fd, STDIN_FILENO);
		close(input_fd);
	}
	if (output_fd != STDOUT_FILENO)
	{
		dup2(output_fd, STDOUT_FILENO);
		close(output_fd);
	}
}

int	ft_open_input_file(char *target)
{
	int	fd;

	fd = open(target, O_RDONLY);
	if (fd < 0)
		perror(target);
	return (fd);
}

int	ft_open_output_file(char *target, int extra_flags)
{
	int	fd;

	fd = open(target, O_WRONLY | O_CREAT | extra_flags, 0644);
	if (fd < 0)
		perror(target);
	return (fd);
}

int	ft_fork_loop(t_cmd *cmds, pid_t *pids, int fd_in, t_shell *shell)
{
	int	fd[2];
	int	fd_new[2];

	fd_new[0] = fd_in;
	if (cmds->next)
		pipe(fd);
	if (cmds->next)
		fd_new[1] = fd[1];
	else
		fd_new[1] = STDOUT_FILENO;
	*pids = ft_fork_child(cmds, fd_new, shell, pids);
	if (fd_in != STDIN_FILENO)
		close(fd_in);
	if (cmds->next)
	{
		close(fd[1]);
		return (fd[0]);
	}
	return (STDIN_FILENO);
}

		// *pids = ft_fork_child(cmds, fd_in, fd[1], shell);
		// *pids = ft_fork_child(cmds, fd_in, STDOUT_FILENO, shell);
