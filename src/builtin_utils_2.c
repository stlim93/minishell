/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils_2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/19 17:11:38 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 17:17:52 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_update_pwd(t_shell *shell, char *old_pwd)
{
	char	*new_pwd;

	new_pwd = getcwd(NULL, 0);
	ft_update_env(shell->envp, "OLDPWD=", old_pwd);
	ft_update_env(shell->envp, "PWD=", new_pwd);
	free(new_pwd);
	return (0);
}
