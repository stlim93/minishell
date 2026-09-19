/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 08:11:11 by cltan             #+#    #+#             */
/*   Updated: 2026/09/19 15:13:26 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

char	*ft_append_char(char *str, char *appendage)
{
	char	*new;
	int		strlen;
	int		appendage_len;

	strlen = ft_strlen(str);
	appendage_len = ft_strlen(appendage);
	new = ft_calloc(strlen + appendage_len + 1, sizeof(char));
	ft_strlcpy(new, str, strlen + 1);
	ft_strlcat(new, appendage, strlen + appendage_len + 1);
	free(str);
	return (new);
}

char	*ft_exit_var(char *result, int status)
{
	char	*value;
	char	*tmp;

	value = ft_itoa(status);
	tmp = ft_strjoin(result, value);
	free(result);
	free(value);
	return (tmp);
}

void	ft_expand_cmd_args(t_cmd *cmd, t_shell *shell)
{
	// int		i;
	// char	*expanded;

	(void)cmd;
	(void)shell;
	// i = 0;
	// while (i < cmd->argc)
	// {
	// 	if (cmd->quote_flag[i] == 1)
	// 	{
	// 		i++;
	// 		continue ;
	// 	}
	// 	expanded = ft_expand_word(cmd->argv[i], shell);
	// 	free(cmd->argv[i]);
	// 	cmd->argv[i] = expanded;
	// 	i++;
	// }
}

void	ft_expand_cmd_redirs(t_cmd *cmd, t_shell *shell)
{
	t_redir	*r;
	char	*expanded;

	r = cmd->redirs;
	while (r)
	{
		expanded = ft_expand_word(r->target, shell);
		free(r->target);
		r->target = expanded;
		r = r->next;
	}
}
