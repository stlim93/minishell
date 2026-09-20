/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/05 13:32:30 by stelim            #+#    #+#             */
/*   Updated: 2026/09/19 14:36:02 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	parse_redir(t_parser *p, t_cmd *cmd)
{
	t_token_type	op;

	op = p->cur->type;
	next_token(p);
	if (!p->cur || p->cur->type != WORD)
	{
		write(2, "syntax error near unexpected token\n", 35);
		p->error = 1;
		return (0);
	}
	cmd_add_redir(cmd, new_redir(op, p->cur->content));
	next_token(p);
	return (1);
}

t_cmd	*parse_command(t_parser *p)
{
	t_cmd	*cmd;

	cmd = ft_calloc(1, sizeof(t_cmd));
	while (p->cur && (p->cur->type == WORD || ft_is_redir(p->cur->type)))
	{
		if (p->cur->type == WORD && ft_strncmp(p->cur->content, "", 1) != 0)
		{
			cmd_add_arg(cmd, p->cur->content, p->cur->quote_flag);
			next_token(p);
		}
		else if (ft_strncmp(p->cur->content, "", 1) == 0)
			next_token(p);
		else if (!parse_redir(p, cmd))
			return (cmd);
	}
	return (cmd);
}

t_cmd	*parse_pipe_tail(t_parser *p, t_cmd *tail)
{
	next_token(p);
	if (!p->cur)
	{
		write(2, "syntax error near unexpected token `newline'\n", 45);
		p->error = 1;
		return (NULL);
	}
	tail->next = parse_command(p);
	return (tail->next);
}

t_cmd	*parse_pipeline(t_token *tokens)
{
	t_parser	p;
	t_cmd		*head;
	t_cmd		*tail;

	p.cur = tokens;
	p.error = 0;
	head = parse_command(&p);
	tail = head;
	if (p.error)
		return (NULL);
	while (p.cur && p.cur->type == PIPE)
		tail = parse_pipe_tail(&p, tail);
	if (p.cur || p.error)
		return (NULL);
	return (head);
}
