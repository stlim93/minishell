/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 08:11:11 by cltan             #+#    #+#             */
/*   Updated: 2026/08/12 08:59:06 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

char	*ft_append_char(char *str, char c)
{
	char	tmp[2];
	char	*new;

	tmp[0] = c;
	tmp[1] = '\0';
	new = ft_strjoin(str, tmp);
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
