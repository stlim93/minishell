/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/11 09:05:00 by cltan             #+#    #+#             */
/*   Updated: 2026/08/12 08:29:55 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_free_token(t_token *token)
{
	t_token	*curr;

	while (token)
	{
		curr = token->next;
		free(token->content);
		free(token);
		token = curr;
	}
}
