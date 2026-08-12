/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug_test.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/12 08:29:29 by cltan             #+#    #+#             */
/*   Updated: 2026/08/12 08:29:32 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_print_token(t_token *token)
{
	while (token)
	{
		printf("Token type: %d | Content: %s\n", token->type, token->content);
		token = token->next;
	}
}
