NAME        = push_swap
NAME_BONUS = checker
CC          = cc
CFLAGS      = -Wall -Wextra -Werror
PRINTF_DIR  = printf
PRINTF      = $(PRINTF_DIR)/libftprintf.a
LIBFT_DIR   = $(PRINTF_DIR)/libft42
LIBFT       = $(LIBFT_DIR)/libft.a
SRCS        = main.c parser.c value_checks.c swap_operations.c push_operations.c lst_pop.c rotate_operations.c reverse_operations.c disorder.c chunk_based_sort.c operations_count.c sort_utils.c simple_sort_utils.c flags.c quick_sort_fix_rotate.c quick_sort_only_top_a.c quick_sort_only_top_b.c quick_sort_small_a.c quick_sort_small_b.c quick_sort.c bench.c insertion_sort.c
BONUS_SRCS = checker.c checker_utils.c parser.c value_checks.c lst_pop.c \
             swap_operations.c push_operations.c rotate_operations.c \
             reverse_operations.c sort_utils.c operations_count.c \
             get_next_line/get_next_line.c get_next_line/get_next_line_utils.c

OBJS        = $(SRCS:.c=.o)
BONUS_OBJS  = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(PRINTF) $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(PRINTF) $(LIBFT) -o $(NAME)

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(PRINTF) $(LIBFT) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(PRINTF) $(LIBFT) -o $(NAME_BONUS)

$(PRINTF):
	$(MAKE) -C $(PRINTF_DIR)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)
	$(MAKE) -C $(PRINTF_DIR) clean
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME) $(NAME_BONUS)
	$(MAKE) -C $(PRINTF_DIR) fclean
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all bonus clean fclean re
