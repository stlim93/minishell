/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 09:05:00 by cltan             #+#    #+#             */
/*   Updated: 2026/09/16 18:27:38 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_free_all(t_cmd *cmds, t_shell *shell)
{
	ft_free_cmds(cmds);
	ft_free_env(shell);
	free(shell->pids);
	rl_clear_history();
	rl_cleanup_after_signal();
}
