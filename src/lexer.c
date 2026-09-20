/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/10 17:13:14 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 15:42:24 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

t_token	*ft_lexer(char *input, t_shell *shell)
{
	t_lexer	lex;

	lex.input = input;
	lex.shell = shell;
	lex.origin = NULL;
	lex.current = NULL;
	lex.i = 0;
	while (input[lex.i])
	{
		while (ft_isspace(input[lex.i]))
			lex.i++;
		if (!input[lex.i])
			break ;
		if (ft_isoperator(input[lex.i]))
			ft_operator_token(&lex);
		else if (ft_word_token(&lex))
			return (NULL);
	}
	return (lex.origin);
}

void	ft_operator_token(t_lexer *l)
{
	char	*input;
	int		*i;

	input = l->input;
	i = &l->i;
	if (input[*i] == '|')
		add_token(&l->origin, &l->current,
			create_token(PIPE, "|"));
	else if (ft_isoperator(input[*i + 1]))
	{
		if (input[*i] == '<' && input[*i + 1] == '<')
			add_token(&l->origin, &l->current, create_token(DELIMITER, "<<"));
		else if (input[*i] == '>' && input[*i + 1] == '>')
			add_token(&l->origin, &l->current, create_token(APPEND, ">>"));
		(*i)++;
	}
	else
	{
		if (input[*i] == '<')
			add_token(&l->origin, &l->current, create_token(DIR_IN, "<"));
		else if (input[*i] == '>')
			add_token(&l->origin, &l->current, create_token(DIR_OUT, ">"));
	}
	(*i)++;
}
