/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_finder.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 05:42:45 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 21:30:15 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_check_executable(char *path)
{
	struct stat	sb;
	int			is_dir;
	int			flag;

	flag = stat(path, &sb);
	is_dir = (sb.st_mode & 0170000) == 0040000;
	if (flag == -1)
		return (1);
	if (is_dir)
		return (2);
	if (access(path, X_OK) != 0)
		return (3);
	return (0);
}

char	*ft_return_path(char **paths, char *bin)
{
	int		i;
	char	*path;
	char	*ret;

	i = 0;
	while (paths[i] != NULL)
	{
		path = ft_strjoin(paths[i], "/");
		ret = ft_strjoin(path, bin);
		free(path);
		if (!ret)
			return (NULL);
		if (ft_check_executable(ret) == 0)
			return (ret);
		free(ret);
		ret = NULL;
		i++;
	}
	return (NULL);
}

void	ft_free_paths(char **strings)
{
	int	string_len;

	string_len = 0;
	while (strings[string_len])
		string_len++;
	while (string_len > 0)
	{
		string_len--;
		free(strings[string_len]);
	}
	free(strings);
	return ;
}

char	*ft_find_executable(char *bin, t_shell *shell)
{
	char	*path;
	char	**envp;
	char	**paths;
	char	*ret;
	int		i;

	i = 0;
	path = NULL;
	envp = shell->envp;
	while (envp[i] != NULL)
	{
		if (ft_strncmp(envp[i], "PATH=", 5) == 0)
		{
			path = ft_strchr(envp[i], '=');
			path++;
			break ;
		}
		i++;
	}
	paths = ft_split(path, ':');
	ret = ft_return_path(paths, bin);
	ft_free_paths(paths);
	return (ret);
}
