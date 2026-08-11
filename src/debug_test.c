#include "../includes/minishell.h"

void	ft_print_token(t_token *token)
{
	while (token)
	{
		printf("Token type: %d | Content: %s\n", token->type, token->content);
		token = token->next;
	}
}