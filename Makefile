# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: cltan <cltan@student.42singapore.sg>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/21 19:35:44 by cltan             #+#    #+#              #
#    Updated: 2026/09/16 15:55:10 by cltan            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	minishell

COMPILER	=	cc
CFLAGS		=	-g -Wall -Wextra -Werror -I includes -I .
HEADER		=	includes/minishell.h

LIBFT_DIR	=	libft
LIBFT		=	$(LIBFT_DIR)/libft.a

SRC_DIR		:=	src
SRC_FILES	=	src/error.c \
				src/executor.c \
				src/executor_redir.c \
				src/executor_utils.c \
				src/expander.c \
				src/expander_utils.c \
				src/free.c \
				src/free_utils.c \
				src/init.c \
				src/lexer.c \
				src/lexer_word.c \
				src/minishell.c \
				src/parser.c \
				src/parser_utils.c \
				src/signals.c \
				src/token.c \
				src/utils.c \
				src/builtin.c \
				src/builtin_cmd.c \
				src/builtin_cmd_2.c \
				src/builtin_utils.c

OBJ_DIR		:=	obj
OBJ_FILES	=	$(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC_FILES))

$(OBJ_DIR)/%.o:	$(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY : all clean fclean re

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJ_FILES) $(LIBFT)
	$(COMPILER) $(CFLAGS) $(OBJ_FILES) -L$(LIBFT_DIR) -lft -lreadline -o $(NAME)

clean:
	rm -f $(OBJ_FILES)
	rm -rf $(OBJ_DIR)
	$(MAKE) clean -C $(LIBFT_DIR)

fclean: clean
	rm -f $(NAME)
	$(MAKE) fclean -C $(LIBFT_DIR)

re: fclean all