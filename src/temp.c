
int	ft_word_token(char *input, int i, t_token **origin, t_token **current)
{
	char	*content;
	int		j;

	j = i;
	while (!ft_isspace(input[j]) && !ft_isoperator(input[j])
		&& input[j] != '"' && input[j] != '\'' && input[j])
		j++;
	if (input[j] == '"' || input[j] == '\'')
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		ft_free_token(*origin);
		return (-1);
	}
	content = ft_substr(input, i, j - i);
	ft_add_token(origin, current, ft_create_token(WORD, content));
	free(content);
	i = j;
	return (i);
}

int	ft_quote_word(char *input, int i, t_token **origin, t_token **current)
{
	char	*content;
	int		j;

	j = i + 1;
	if (input[i] == '\'')
		while (input[j] != '\'' && input[j])
			j++;
	else if (input[i] == '"')
		while (input[j] != '"' && input[j])
			j++;
	if (!input[j])
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		ft_free_token(*origin);
		return (-1);
	}
	content = ft_substr(input, i + 1, j - i - 1);
	ft_add_token(origin, current, ft_create_token(WORD, content));
	free(content);
	i = j + 1;
	return (i);
}