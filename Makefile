# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: javi <javi@student.42.fr>                  +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/25 11:17:05 by javi              #+#    #+#              #
#    Updated: 2025/10/28 09:09:46 by javi             ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

MAKEFLAGS += --no-print-directory

PURPLE	= \033[38;5;141m
GREEN	= \033[38;5;46m
RESET	= \033[0m
BOLD	= \033[1m
CLEAR	= \r\033[Ks

NAME		= philo
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread -I $(INC_DIR)

INC_DIR		= inc
SRC_DIR		= src/
SRC			=	philo.c \
				shinigami.c \
				init.c \
				routine.c \
				print.c	\
				utils.c \
				valid_tools.c \

OBJ_DIR		= obj/
OBJ			= $(addprefix $(OBJ_DIR), $(SRC:.c=.o))
HEADERS		= $(INC_DIR)/philo.h

TOTAL_FILES	= $(words $(SRC))
CURR_FILE	= 0
PERCENT		= $(shell echo "$(CURR_FILE) * 100 / $(TOTAL_FILES)" | bc)

all:  $(OBJ_DIR) $(NAME)

$(NAME): $(OBJ)
	@$(CC) $(CFLAGS) $(OBJ) -o $(NAME)
	@printf "\r\033[K$(RESET)$(GREEN)»$(RESET) [$(PURPLE)$(BOLD)PHILO$(RESET)]: \tCompiled  ["
	@printf "%*s" 20 "" | tr ' ' '='
	@printf "] "
	@printf "100%% "
	@printf "$(GREEN)Complete!$(RESET)\n"

$(OBJ_DIR)%.o: $(SRC_DIR)%.c $(HEADERS)
	@$(CC) $(CFLAGS) -c $< -o $@
	@$(eval CURR_FILE = $(shell echo "$(CURR_FILE) + 1" | bc))
	@$(eval PERCENT = $(shell echo "$(CURR_FILE) * 100 / $(TOTAL_FILES)" | bc))
	@printf "\r\033[K"
	@printf "$(GREEN)»$(RESET) [$(PURPLE)$(BOLD)PHILO$(RESET)]: \tCompiling... ["
	@printf "%*s" $(shell echo "$(PERCENT) * 20 / 100" | bc) "" | tr ' ' '='
	@printf "%*s" $(shell echo "20 - ($(PERCENT) * 20 / 100)" | bc) "" | tr ' ' '.'
	@printf "] %3d%% %s" $(PERCENT)
	@printf " %s" $(notdir $<)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm $(NAME)
	@printf "$(GREEN)»$(RESET) [$(PURPLE)$(BOLD)PHILO$(RESET)]: \t$(GREEN)Full clean$(RESET)\n"

re: fclean all

.PHONY: all clean fclean re
