/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_word.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 06:36:34 by cltan             #+#    #+#             */
/*   Updated: 2026/08/12 09:17:19 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	ft_word_token(char *input, int i, t_token **origin, t_token **current)
{
	char	*content;
	char	*buffer;
	char	*tmp;
	int		single;

	single = 0;
	content = ft_strdup("");
	while (input[i] && !ft_isspace(input[i]) && !ft_isoperator(input[i]))
	{
		buffer = ft_process_word(input, &i, &single);
		if (!buffer)
		{
			free(content);
			ft_free_token(*origin);
			return (-1);
		}
		tmp = ft_strjoin(content, buffer);
		free(content);
		free(buffer);
		content = tmp;
	}
	if (ft_tokenise(content, single, origin, current) == -1)
		return (-1);
	return (i);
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

char	*ft_process_word(char *input, int *i, int *single)
{
	if (input[*i] == '\'')
	{
		*single = 1;
		return (ft_quote(input, i));
	}
	else if (input[*i] == '"')
		return (ft_quote(input, i));
	return (ft_regular(input, i));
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
