/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cmd_2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/14 11:39:17 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 17:05:33 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int	ft_export_validation(char *arg)
{
	int	i;

	i = 0;
	if (!arg || (!ft_isalpha(arg[i]) && arg[i] != '_'))
		return (0);
	i++;
	while (arg[i] && arg[i] != '=')
	{
		if (!ft_isalnum(arg[i]) && arg[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

int	ft_export(t_cmd *cmd, t_shell *shell)
{
	int	i;

	if (cmd->argc == 1)
		return (ft_env(shell->envp));
	i = 1;
	while (cmd->argv[i])
	{
		if (!ft_export_validation(cmd->argv[i]))
		{
			ft_putstr_fd("minishell: export: `", 2);
			ft_putstr_fd(cmd->argv[i], 2);
			ft_putstr_fd("': not a valid identifier\n", 2);
			shell->exit_status = 1;
			i++;
			continue ;
		}
		if (ft_strchr(cmd->argv[i], '='))
			ft_set_env(cmd->argv[i], shell);
		i++;
	}
	return (shell->exit_status);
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
