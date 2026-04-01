# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jda-cost <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/29 12:53:37 by jda-cost          #+#    #+#              #
#    Updated: 2026/03/27 09:46:28 by jda-cost         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
LIBFT = ./libft/libft.a
CC = cc
CFLAGS = -Wall -Wextra -Werror -I. -g

SRC = main.c \
	  src/expand/expand.c \
	  src/expand/expand_part.c \
      src/lexer/lexer.c \
      src/lexer/lexer_part.c \
      src/parser/parcer.c \
      src/parser/parser_part.c \
      src/executor/executor.c \
      src/executor/executor_part.c \
      src/builtins/builtins.c \
      src/builtins/builtins_part.c \
      src/builtins/env.c \
      src/builtins/env_part.c \
      src/builtins/redir.c \
      src/builtins/sinal.c \
      src/builtins/sinal_part.c \
      src/builtins/export.c \
      src/builtins/export_part.c \
      src/builtins/unset.c \
      src/frees/frees.c

OBJ = $(SRC:.c=.o)
HEADER = minishell.h

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -lreadline -o $(NAME)

$(LIBFT):
	$(MAKE) -C libft

$(OBJ): $(HEADER)

clean:
	rm -f $(OBJ)
	$(MAKE) -C libft clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean

re: fclean all

.PHONY: all clean fclean re
