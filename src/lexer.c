/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/10 17:13:14 by cltan             #+#    #+#             */
/*   Updated: 2026/08/11 09:20:39 by cltan            ###   ########.fr       */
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
		else if (input[i] == '\'' || input[i] == '"')
		{
			i = ft_quote_word(input, i, &origin, &current);
			if (i == -1)
				return (NULL);
		}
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

int	ft_word_token(char *input, int i, t_token **origin, t_token **current)
{
	char	*content;
	int		j;

	j = i;
	while (!ft_isspace(input[j]) && !ft_isoperator(input[j])
		&& input[j] != '"' && input[j] != '\'' && input[j])
		j++;
	if (input[j] == '"' || input[j] == '\'')
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		ft_free_token(*origin);
		return (-1);
	}
	content = ft_substr(input, i, j - i);
	ft_add_token(origin, current, ft_create_token(WORD, content));
	free(content);
	i = j;
	return (i);
}

int	ft_quote_word(char *input, int i, t_token **origin, t_token **current)
{
	char	*content;
	int		j;

	j = i + 1;
	if (input[i] == '\'')
		while (input[j] != '\'' && input[j])
			j++;
	else if (input[i] == '"')
		while (input[j] != '"' && input[j])
			j++;
	if (!input[j])
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		ft_free_token(*origin);
		return (-1);
	}
	content = ft_substr(input, i + 1, j - i - 1);
	ft_add_token(origin, current, ft_create_token(WORD, content));
	free(content);
	i = j + 1;
	return (i);
}
