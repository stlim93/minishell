/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stelim <stelim@student.42singapore.sg>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/10 16:24:12 by stelim            #+#    #+#             */
/*   Updated: 2026/08/10 16:24:47 by stelim           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void handle_sigint(int sig) {
	(void)sig; // Suppress unused variable warning

	// 1. Move the cursor physically to a new line
	printf("\n");

	// 2. Clear the characters currently in the Readline buffer
	rl_replace_line("", 0);

	// 3. Inform Readline that the cursor moved to a new line
	rl_on_new_line();

	// 4. Force Readline to redraw the prompt and clear text
	rl_redisplay();
}


int main(void)
{
	signal(SIGINT, handle_sigint);
	char *input;

	while (1)
	{
		// 1. Read input from the terminal
		input = readline("minishell% ");
		
		// Handle Control+D (EOF)
		if (!input)
			break;

		// 2. Add non-empty lines to the history list
		if (*input != '\0')
			add_history(input);

		// Check for an explicit exit command
		if (strcmp(input, "exit") == 0)
		{
			free(input);
			break;
		}

		// Process your command here...
		printf("You entered: %s\n", input);
		
		// Readline allocations must be freed after use
		free(input); 
	}

	// 3. Clear everything and free history memory before exiting
	rl_clear_history();
	printf("History cleared. Goodbye!\n");

	return (0);
}
