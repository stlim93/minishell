/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/10 17:47:21 by cltan             #+#    #+#             */
/*   Updated: 2026/09/17 04:50:25 by cltan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	ft_arg_error(char **av, char **envp)
{
	(void)av;
	(void)envp;
	ft_putstr_fd("minishell: too many arguments\n", 2);
	exit(1);
}
