/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/16 15:38:43 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 14:35:32 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_free_token(t_token *token)
{
	t_token	*curr;

	if (!token)
		return ;
	while (token)
	{
		curr = token->next;
		free(token->content);
		free(token);
		token = curr;
	}
}

void	ft_free_argv(int argc, char **argv)
{
	int	i;

	i = argc;
	while (i-- > 0)
		free(argv[i]);
	free(argv);
}

void	ft_free_cmds(t_cmd *cmds)
{
	t_cmd	*tmp;

	while (cmds)
	{
		tmp = cmds->next;
		ft_free_argv(cmds->argc, cmds->argv);
		ft_free_redir(cmds->redirs);
		free(cmds->quote_flag);
		free(cmds);
		cmds = tmp;
	}
}

void	ft_free_redir(t_redir *redir)
{
	t_redir	*tmp;

	while (redir)
	{
		tmp = redir->next;
		free(redir->target);
		free(redir);
		redir = tmp;
	}
}

void	ft_free_env(t_shell *shell)
{
	int	i;

	i = 0;
	while (shell->envp[i])
	{
		free(shell->envp[i]);
		i++;
	}
	free(shell->envp);
	shell->envp = NULL;
}
