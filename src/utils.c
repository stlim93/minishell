/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 07:50:05 by cltan             #+#    #+#             */
/*   Updated: 2026/09/16 17:18:54 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_isoperator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n');
}

int	ft_isnumeric(char *s)
{
	int	i;

	i = 0;
	if (s[i] == '-' || s[i] == '+')
		i++;
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (0);
		i++;
	}
	return (1);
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
	{
		string_len++;
	}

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
	int		i;
	char	*ret;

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
