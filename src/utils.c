/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 07:50:05 by cltan             #+#    #+#             */
/*   Updated: 2026/09/12 19:12:16 by stelim           ###   ########.fr       */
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

char	*find_executable(char *bin, char *envp[])
{
	char	*path;
	char	**paths;
	int		i;

	i = 0;
	path = NULL;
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
	i = 0;
	while (paths[i] != NULL)
	{
		path = ft_strjoin(paths[i], bin);
		if (access(path, X_OK) == 0)
			return (path);
		i++;
	}
	return (NULL);
}
