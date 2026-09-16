/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/12 17:29:01 by stelim            #+#    #+#             */
/*   Updated: 2026/09/13 17:46:07 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	next_token(t_parser *p)
{
	if (p->cur)
		p->cur = p->cur->next;
}

int	ft_is_redir(t_token_type type)
{
	if (type == DIR_IN || type == DIR_OUT
		|| type == DELIMITER || type == APPEND)
		return (1);
	return (0);
}

void	cmd_add_arg(t_cmd *cmd, char *raw_word)
{
	char	**new_argv;
	int		i;

	new_argv = malloc(sizeof(char *) * (cmd->argc + 2));
	i = 0;
	while (i < cmd->argc)
	{
		new_argv[i] = cmd->argv[i];
		i++;
	}
	new_argv[i] = ft_strdup(raw_word);
	new_argv[i + 1] = NULL;
	free(cmd->argv);
	cmd->argv = new_argv;
	cmd->argc++;
}

void	cmd_add_redir(t_cmd *cmd, t_redir *r)
{
	t_redir	*tail;

	if (!cmd->redirs)
	{
		cmd->redirs = r;
		return ;
	}
	tail = cmd->redirs;
	while (tail->next)
		tail = tail->next;
	tail->next = r;
}

t_redir	*new_redir(t_token_type type, char *target)
{
	t_redir	*r;

	r = malloc(sizeof(t_redir));
	r->type = type;
	r->target = ft_strdup(target);
	r->next = NULL;
	return (r);
}
