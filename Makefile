NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

SRCS = main.c \
       src/parser.c \
       src/log.c \
       src/dongle/dongle.c \
       src/dongle/dongle_actions.c \
       src/operations/time_utils.c \
       src/operations/burnout_monitor.c \
       src/operations/coder_helpers.c \
       src/scheduler/fifo_scheduler.c \
       src/scheduler/edf_scheduler.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
