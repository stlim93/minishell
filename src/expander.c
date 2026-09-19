/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 06:58:28 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 14:26:23 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_expander(t_cmd *cmd_list, t_shell *shell)
{
	t_cmd	*cmd;

	cmd = cmd_list;
	while (cmd)
	{
		ft_expand_cmd_args(cmd, shell);
		ft_expand_cmd_redirs(cmd, shell);
		cmd = cmd->next;
	}
}

char	*ft_expand_word(char *original, t_shell *shell)
{
	char	*result;
	char	tmp[2];
	int		i;

	result = ft_strdup("");
	i = 0;
	while (original[i])
	{
		if (original[i] != '$')
		{
			tmp[0] = original[i];
			tmp[1] = '\0';
			result = ft_append_char(result, tmp);
			i++;
		}
		else
			result = ft_expand_var(result, original, &i, shell);
	}
	return (result);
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
