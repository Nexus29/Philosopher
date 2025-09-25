# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: glancell <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/25 23:20:38 by glancell          #+#    #+#              #
#    Updated: 2025/04/23 11:17:41 by glancell         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= philo_bonus

INCLUDES = ./include/
SRCDIR   = ./src/
OBJDIR   = objs/

SRC      = $(SRCDIR)main.c $(SRCDIR)init.c $(SRCDIR)routine.c $(SRCDIR)utility.c $(SRCDIR)monitor.c

OBJ      = $(SRC:$(SRCDIR)%.c=$(OBJDIR)%.o)

CC       = cc
CFLAGS   = -Wall -Wextra -Werror
CFINC    = -I$(INCLUDES)

RM       = rm -f
ARCHIVE  = ar rc $(LIBFT)

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	@echo "Generating $(NAME) executable..."
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ) -lpthread
	@echo "$(NAME) created!"

$(OBJDIR)%.o: $(SRCDIR)%.c
	@mkdir -p $(OBJDIR)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -g -c $(CFINC) $< -o $@
	@echo "$< compiled"

clean:
	@echo "Cleaning object files..."
	$(RM) -rf $(OBJDIR)
	@echo "Objects deleted"

fclean: clean
	@echo "Cleaning $(NAME)..."
	$(RM) $(NAME)
	@echo "$(NAME) deleted!"

re: fclean all
	@echo "Rebuilding everything..."

.PHONY: clean fclean all re
