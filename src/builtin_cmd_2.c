/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cmd_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 11:39:17 by cltan             #+#    #+#             */
/*   Updated: 2026/09/14 13:19:38 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_export(t_cmd *cmd, t_shell *shell)
{
	int	i;

	if (cmd->argc == 1)
		return (ft_env(shell->envp));
	i = 1;
	while (cmd->argv[i])
	{
		ft_set_env(cmd->argv[i], shell);
		i++;
	}
	return (0);
}

void	ft_set_env(char *arg, t_shell *shell)
{
	char	*eq;
	char	*key;
	char	*value;

	eq = ft_strchr(arg, '=');
	if (!eq)
		return ;
	key = ft_substr(arg, 0, eq - arg + 1);
	value = eq + 1;
	if (ft_var_exists(shell->envp, key))
		ft_update_env(shell->envp, key, value);
	else
		ft_add_env(shell, key, value);
	free(key);
}

int	ft_unset(t_cmd *cmd, t_shell *shell)
{
	int	i;

	if (cmd->argc == 1)
		return (0);
	i = 1;
	while (cmd->argv[i])
	{
		ft_remove_env(cmd->argv[i], shell);
		i++;
	}
	return (0);
}
