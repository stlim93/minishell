/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 06:58:28 by cltan             #+#    #+#             */
/*   Updated: 2026/08/12 08:55:18 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_expander(t_token *token, t_shell *shell)
{
	while (token)
	{
		if (token->type == WORD && !(token->quote_flag))
			ft_expand_word(token, shell);
		token = token->next;
	}
}

void	ft_expand_word(t_token *token, t_shell *shell)
{
	char	*result;
	int		i;

	result = ft_strdup("");
	i = 0;
	while ((token->content)[i])
	{
		if ((token->content)[i] != '$')
		{
			result = ft_append_char(result, (token->content)[i]);
			i++;
		}
		else
			result = ft_expand_var(result, token->content, &i, shell);
	}
	free(token->content);
	token->content = result;
}

char	*ft_expand_var(char *result, char *content, int *i, t_shell *shell)
{
	char	*search;
	char	*value;
	char	*tmp;

	(*i)++;
	if (content[*i] == '?')
	{
		result = ft_exit_var(result, shell->exit_status);
		(*i)++;
	}
	else
	{
		search = ft_get_var(content, i);
		value = ft_var_value(search, shell->envp);
		free(search);
		if (value)
		{
			tmp = ft_strjoin(result, value);
			free(result);
			result = tmp;
		}
	}
	return (result);
}

char	*ft_get_var(char *content, int *i)
{
	int	start;

	start = *i;
	while (content[*i] && (ft_isalnum(content[*i]) || content[*i] == '_'))
		(*i)++;
	return (ft_substr(content, start, *i - start));
}

char	*ft_var_value(char *search, char **envp)
{
	int	i;
	int	len;

	len = ft_strlen(search);
	i = 0;
	while (envp[i])
	{
		if (ft_strncmp(envp[i], search, len) == 0 && envp[i][len] == '=')
			return (envp[i] + len + 1);
		i++;
	}
	return (NULL);
}
