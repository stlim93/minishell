/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_redir.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 23:09:44 by stelim            #+#    #+#             */
/*   Updated: 2026/09/17 05:52:31 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static char	*ft_read_line(int fd)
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

static int	ft_heredoc(char *delimiter, int real_stdin)
{
	int		fd[2];
	char	*line;
	int		delim_len;

	if (pipe(fd) < 0)
		return (-1);
	delim_len = ft_strlen(delimiter);
	while (1)
	{
		write(2, ">", 1);
		line = ft_read_line(real_stdin);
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

int	ft_get_redir_fd(t_redir *r, int real_stdin)
{
	if (r->type == DIR_IN)
		return (ft_open_input_file(r->target));
	if (r->type == DELIMITER)
		return (ft_heredoc(r->target, real_stdin));
	if (r->type == APPEND)
		return (ft_open_output_file(r->target, O_APPEND));
	return (ft_open_output_file(r->target, O_TRUNC));
}

static int	ft_apply_redir(t_redir *r, int read_stdin)
{
	int	fd;
	int	is_input;

	fd = ft_get_redir_fd(r, read_stdin);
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

void	ft_redirect(t_cmd *cmds, t_shell *shell)
{
	t_redir	*r;
	int		real_stdin;

	real_stdin = dup(STDIN_FILENO);
	r = cmds->redirs;
	while (r)
	{
		if (ft_apply_redir(r, real_stdin) < 0)
		{
			ft_free_all(shell->cmds, shell);
			exit(1);
		}
		r = r->next;
	}
	close(real_stdin);
}
