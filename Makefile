NAME := codexion

COMPILE := cc -Wall -Werror -Wextra -pthread -g -I./includes

SRCS := srcs/main.c \
		srcs/heap/heap_compare.c \
		srcs/heap/heap_init.c \
		srcs/heap/heap_queue.c \
		srcs/coder/compile.c \
		srcs/coder/init.c \
		srcs/coder/lone_coder.c \
		srcs/coder/routine.c \
		srcs/dongle/acquire.c \
		srcs/dongle/condition.c \
		srcs/dongle/dongle.c \
		srcs/dongle/init.c \
		srcs/dongle/request.c \
		srcs/dongle/wait.c \
		srcs/logging/log.c \
		srcs/monitor/monitor.c \
		srcs/parser/config.c \
		srcs/parser/parser.c \
		srcs/simulation/destroy.c \
		srcs/simulation/init.c \
		srcs/simulation/state.c \
		srcs/simulation/threads.c \
		srcs/time/time.c

OBJS := $(SRCS:.c=.o)

ARGS ?=

all: $(NAME)

$(NAME): $(OBJS)
	$(COMPILE) $(OBJS) -o $(NAME)

%.o: %.c
	$(COMPILE) -c $< -o $@

clean:
	@rm -fr $(OBJS)

fclean: clean
	@rm -fr $(NAME)

debug: re
	gdb $(NAME) $(ARGS)

re: fclean all

run: $(NAME)
	./$(NAME) $(ARGS)

.PHONY: all clean fclean re debug run
