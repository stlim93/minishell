/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/13 11:56:10 by stelim            #+#    #+#             */
/*   Updated: 2026/09/14 08:26:23 by cltan            ###   ########.fr       */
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

char	*ft_read_line(int fd)
{
	char	one[2];
	char	*line;
	int		got;
	int		n;

	line = ft_strdup("");
	got = 0;
	one[1] = '\0';
	while (1)
	{
		n = read(fd, one, 1);
		if (n <= 0 || one[0] == '\n')
			break ;
		got = 1;
		line = ft_append_char(line, one);
	}
	if (!got && n <= 0)
	{
		free(line);
		return (NULL);
	}
	return (line);
}

int	ft_heredoc(char *delimiter)
{
	int		fd[2];
	char	*line;
	int		delim_len;

	pipe(fd);
	delim_len = ft_strlen(delimiter);
	while (1)
	{
		write(2, ">", 1);
		line = ft_read_line(STDIN_FILENO);
		if (!line || ft_strncmp(line, delimiter, delim_len) == 0)
		{
			free(line);
			break ;
		}
		write(fd[1], line, ft_strlen(line));
		write(fd[1], "\n", 1);
		free(line);
	}
	close(fd[1]);
	return (fd[0]);
}

int	ft_get_redir_fd(t_redir *r)
{
	if (r->type == DIR_IN)
		return (ft_open_input_file(r->target));
	if (r->type == DELIMITER)
		return (ft_heredoc(r->target));
	if (r->type == APPEND)
		return (ft_open_output_file(r->target, O_APPEND));
	return (ft_open_output_file(r->target, O_TRUNC));

}

int	ft_apply_redir(t_redir *r)
{
	int	fd;
	int	is_input;

	fd = ft_get_redir_fd(r);
	if (fd < 0)
		return (-1);
	is_input = (r->type == DIR_IN || r->type == DELIMITER);
	if (is_input)
		dup2(fd, STDIN_FILENO);
	else
		dup2(fd, STDOUT_FILENO);
	close(fd);
	return (0);
}

void	ft_redirect(t_cmd *cmds)
{
	t_redir	*r;

	r = cmds->redirs;
	while (r)
	{
		if (ft_apply_redir(r) < 0)
			exit(1);
		r = r->next;
	}
}

static void	ft_exec_child(t_cmd *cmds, int input_fd, int output_fd, t_shell *shell)
{
	char	*path;

	ft_join_children(input_fd, output_fd);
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

int	ft_fork_child(t_cmd *cmds, int input_fd, int output_fd, t_shell *shell)
{
	pid_t	pid;

	pid = fork();
	if (pid == 0)
		ft_exec_child(cmds, input_fd, output_fd, shell);
	return (pid);
}

static pid_t	*ft_fork(t_cmd *cmds, t_shell *shell, int n)
{
	pid_t	*pids;
	int		fd_in;
	int		fd[2];
	int		pos;

	pids = malloc(sizeof(pid_t) * n);
	fd_in = STDIN_FILENO;
	pos = 0;
	while (cmds)
	{
		if (cmds->next)
			pipe(fd);
		if (cmds->next)
			pids[pos] = ft_fork_child(cmds, fd_in, fd[1], shell);
		else
			pids[pos] = ft_fork_child(cmds, fd_in, STDOUT_FILENO, shell);
		if (fd_in != STDIN_FILENO)
			close(fd_in);
		if (cmds->next)
		{
			close(fd[1]);
			fd_in = fd[0];
		}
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
