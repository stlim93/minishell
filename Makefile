# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: stelim <stelim@student.42singapore.sg>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/21 19:35:44 by cltan             #+#    #+#              #
#    Updated: 2026/09/13 12:39:54 by stelim           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		=	minishell

COMPILER	=	cc
CFLAGS		=	-Wall -Wextra -Werror -I includes -I .
HEADER		=	includes/minishell.h

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRC_DIR		:=	src
SRC_FILES	=	$(shell find $(SRC_DIR) -name "*.c")

OBJ_DIR		:=		obj
OBJ_FILES	=	$(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC_FILES))

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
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
	$(MAKE) clean -C $(LIBFT_DIR)

fclean: clean
	rm -f $(NAME)
	$(MAKE) fclean -C $(LIBFT_DIR)

re: fclean all