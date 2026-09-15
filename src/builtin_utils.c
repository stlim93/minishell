/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 11:07:36 by cltan             #+#    #+#             */
/*   Updated: 2026/09/15 07:47:51 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_update_env(char **envp, char *key, char *value)
{
	int		i;
	char	*tmp;
	char	*new;

	new = ft_strjoin(key, value);
	i = 0;
	while (envp[i])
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

int	ft_var_exists(char **envp, char *key)
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(key);
	while (envp[i])
	{
		if (ft_strncmp(envp[i], key, len) == 0)
			return (1);
		i++;
	}
	return (0);
}

void	ft_add_env(t_shell *shell, char *key, char *value)
{
	int		i;
	char	**new_envp;

	i = 0;
	while (shell->envp[i])
		i++;
	new_envp = malloc(sizeof(char *) * (i + 2));
	i = 0;
	while (shell->envp[i])
	{
		new_envp[i] = ft_strdup(shell->envp[i]);
		free(shell->envp[i]);
		i++;
	}
	new_envp[i] = ft_strjoin(key, value);
	i++;
	new_envp[i] = NULL;
	free(shell->envp);
	shell->envp = new_envp;
}

void	ft_remove_env(char *arg, t_shell *shell)
{
	int		i;
	int		len;
	char	*tmp;

	i = 0;
	len = ft_strlen(arg);
	while (shell->envp[i] && !(ft_strncmp(shell->envp[i], arg, len) == 0
			&& shell->envp[i][len] == '='))
		i++;
	if (!shell->envp[i])
		return ;
	tmp = shell->envp[i];
	while (shell->envp[i + 1])
	{
		shell->envp[i] = shell->envp[i + 1];
		i++;
	}
	shell->envp[i] = NULL;
	free(tmp);
}
