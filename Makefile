# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: stelim <stelim@student.42singapore.sg>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/21 19:35:44 by cltan             #+#    #+#              #
#    Updated: 2026/09/13 00:25:06 by stelim           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	minishell

COMPILER	=	cc
CFLAGS		=	-Wall -Wextra -Werror -I includes -I .
HEADER		=	includes/minishell.h

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRC_DIR		=	src
SRC_FILES	=	minishell.c \
				init.c \
				signals.c \
				error.c \
				lexer.c \
				lexer_word.c \
				token.c \
				expander.c \
				expander_utils.c \
				utils.c \
				free.c \
				parser_utils.c \
				parser.c \
				debug_test.c

OBJ_FILES	=	$(addprefix $(SRC_DIR)/, $(SRC_FILES:%.c=%.o))

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c $(HEADER)
	$(COMPILER) $(CFLAGS) -c $< -o $@

.PHONY : all clean fclean re

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJ_FILES) $(LIBFT)
	$(COMPILER) $(CFLAGS) $(OBJ_FILES) -L$(LIBFT_DIR) -lft -lreadline -o $(NAME)

clean:
	rm -f $(OBJ_FILES)
	$(MAKE) clean -C $(LIBFT_DIR)

fclean: clean
	rm -f $(NAME)
	$(MAKE) fclean -C $(LIBFT_DIR)

re: fclean all