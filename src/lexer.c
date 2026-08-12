/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/10 17:13:14 by cltan             #+#    #+#             */
/*   Updated: 2026/08/12 06:37:20 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

t_token	*ft_lexer(char *input)
{
	t_token	*origin;
	t_token	*current;
	int		i;

	origin = NULL;
	current = NULL;
	i = 0;
	while (input[i])
	{
		while (ft_isspace(input[i]))
			i++;
		if (!input[i])
			break ;
		if (ft_isoperator(input[i]))
			i = ft_operator_token(input, i, &origin, &current);
		else
		{
			i = ft_word_token(input, i, &origin, &current);
			if (i == -1)
				return (NULL);
		}
	}
	return (origin);
}

int	ft_operator_token(char *input, int i, t_token **origin, t_token **current)
{
	if (input[i] == '|')
		ft_add_token(origin, current, ft_create_token(PIPE, "|"));
	else if (ft_isoperator(input[i + 1]))
	{
		if (input[i] == '<' && input[i + 1] == '<')
		{
			ft_add_token(origin, current, ft_create_token(DELIMITER, "<<"));
			i++;
		}
		else if (input[i] == '>' && input[i + 1] == '>')
		{
			ft_add_token(origin, current, ft_create_token(APPEND, ">>"));
			i++;
		}
	}
	else
	{
		if (input[i] == '<')
			ft_add_token(origin, current, ft_create_token(DIR_IN, "<"));
		else if (input[i] == '>')
			ft_add_token(origin, current, ft_create_token(DIR_OUT, ">"));
	}
	i++;
	return (i);
}
