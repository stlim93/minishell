/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_finder.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 05:42:45 by cltan             #+#    #+#             */
/*   Updated: 2026/09/17 05:52:01 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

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
		if (access(ret, X_OK) == 0)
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
	if (!ret && access(bin, X_OK) == 0)
		ret = bin;
	ft_free_paths(paths);
	return (ret);
}
