FILES = ../execution/main.c \
../execution/test1.c \
../utils/split_strjoin_utils.c \
../utils/getPath_strjoin3.c \
../utils/strdup_strlen_utils.c \
../execution/builtins_check.c \
../execution/heredoc.c \
../builtins/cd.c \
../builtins/echo.c \
../builtins/env.c \
../builtins/exit.c \
../builtins/pwd.c \
../builtins/unset.c \
../utils/utils.c \
../utils/helpers_env.c \
../utils/unset_utils.c \
../execution/signals.c \
../execution/rederection.c \
../utils/utils_env.c \
../utils/itoa.c \
../execution/prepare_heredoc.c \
../execution/exit_status.c

LIB = $(shell brew --prefix readline)
INCLUDE = -I$(HOME)/Desktop/homebrew/opt/readline/include
READLINE = -L$(HOME)/Desktop/homebrew/opt/readline/lib




OBJS = ${FILES:%.c=%.o}
CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(LIB)/include -fsanitize=address -g3
FLAG = -L$(LIB)/lib -lreadline
NAME = minishell #execute

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(READLINE) $(FLAG) -lreadline

%.o: %.c execution.h
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
