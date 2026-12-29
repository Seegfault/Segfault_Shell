NAME      = myshell_dbg
ASAN_NAME = myshell_asan

CC     = gcc
CFLAGS = -g -Wall -Wextra -Werror -Iinclude
ASAN   = -fsanitize=address -fno-omit-frame-pointer

SRC = $(wildcard src/*.c)
HDR = $(wildcard include/*.h)

all: $(NAME)

$(NAME): $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o $@

asan: $(ASAN_NAME)

$(ASAN_NAME): $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(ASAN) $(SRC) -o $@

clean:
	rm -f $(NAME) $(ASAN_NAME)

re: clean all

.PHONY: all asan clean re