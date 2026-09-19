/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/10 17:13:14 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 15:06:58 by cltan            ###   ########.fr       */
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

void	ft_operator_token(t_lexer *lexer)
{
	char	*input;
	int		*i;

	input = lexer->input;
	i = &lexer->i;
	if (input[*i] == '|')
		ft_add_token(&lexer->origin, &lexer->current, 
			ft_create_token(PIPE, "|"));
	else if (ft_isoperator(input[*i + 1]))
	{
		if (input[*i] == '<' && input[*i + 1] == '<')
		{
			ft_add_token(&lexer->origin, &lexer->current, 
				ft_create_token(DELIMITER, "<<"));
			(*i)++;
		}
		else if (input[*i] == '>' && input[*i + 1] == '>')
		{
			ft_add_token(&lexer->origin, &lexer->current, 
				ft_create_token(APPEND, ">>"));
			(*i)++;
		}
	}
	else
	{
		if (input[*i] == '<')
			ft_add_token(&lexer->origin, &lexer->current, 
				ft_create_token(DIR_IN, "<"));
		else if (input[*i] == '>')
			ft_add_token(&lexer->origin, &lexer->current, 
				ft_create_token(DIR_OUT, ">"));
	}
	(*i)++;
}
