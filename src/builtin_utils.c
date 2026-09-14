/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 11:07:36 by cltan             #+#    #+#             */
/*   Updated: 2026/09/14 11:33:10 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_update_envp(char **envp, char *key, char *value)
{
	int		i;
	char	*tmp;
	char	*new;

	new = ft_strjoin(key, value);
	i = 0;
	while(envp[i])
	{
		if (ft_strncmp(envp[i], key, ft_strlen(key)) == 0)
		{
			tmp = envp[i];
			envp[i] = new;
			free(tmp);
			return ;
		}
		i++;
	}
	free(new);
}

char	*ft_home_value(char *home, char **envp)
{
	int	i;
	int	len;

	len = ft_strlen(home);
	i = 0;
	while (envp[i])
	{
		if ((ft_strncmp(envp[i], home, len) == 0) && envp[i][len] == '=')
			return (envp[i] + len + 1);
		i++;
	}
	return (NULL);
}
