/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 06:36:34 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 15:06:42 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_word_token(t_lexer *lexer)
{
	char	*content;
	char	*buffer;
	char	*tmp;

	content = ft_strdup("");
	while (lexer->input[lexer->i] && !ft_isspace(lexer->input[lexer->i])
		&& !ft_isoperator(lexer->input[lexer->i]))
	{
		buffer = ft_process_word(lexer);
		if (!buffer)
		{
			free(content);
			ft_free_token(lexer->origin);
			return (-1);
		}
		tmp = ft_strjoin(content, buffer);
		free(content);
		free(buffer);
		content = tmp;
	}
	ft_add_token(&lexer->origin, &lexer->current, 
		ft_create_token(WORD, content));
	free(content);
	return (0);
}

char	*ft_quote(char *input, int *i)
{
	char	*content;
	int		j;

	j = *i + 1;
	if (input[*i] == '\'')
		while (input[j] != '\'' && input[j])
			j++;
	else if (input[*i] == '"')
		while (input[j] != '"' && input[j])
			j++;
	if (!input[j])
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		return (NULL);
	}
	content = ft_substr(input, *i + 1, j - *i - 1);
	*i = j + 1;
	return (content);
}

char	*ft_regular(char *input, int *i)
{
	char	*content;
	int		j;

	j = *i;
	while (!ft_isspace(input[j]) && !ft_isoperator(input[j])
		&& input[j] != '"' && input[j] != '\'' && input[j])
		j++;
	content = ft_substr(input, *i, j - *i);
	*i = j;
	return (content);
}

char	*ft_process_word(t_lexer *lexer)
{
	char	*raw;
	char	*expanded;

	if (lexer->input[lexer->i] == '\'')
		return (ft_quote(lexer->input, &lexer->i));
	else if (lexer->input[lexer->i] == '"')
	{
		raw = ft_quote(lexer->input, &lexer->i);
		if (!raw)
			return (NULL);
		expanded = ft_expand_word(raw, lexer->shell);
		free(raw);
		return (expanded);
	}
	raw = ft_regular(lexer->input, &lexer->i);
	if (!raw)
		return (NULL);
	expanded = ft_expand_word(raw, lexer->shell);
	free(raw);
	return (expanded);
}

int	ft_tokenise(char *word, int single, t_token **origin, t_token **current)
{
	t_token	*new;

	new = ft_create_token(WORD, word);
	if (!new)
		return (-1);
	new->quote_flag = single;
	ft_add_token(origin, current, new);
	free(word);
	return (0);
}
