CC      = gcc
CFLAGS  = -g -O0 -Wall -Wextra -pthread
SRCS    = $(wildcard */*.c)
BINS    = $(SRCS:.c=.out)

all: $(BINS)

%.out: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS) */core* */vgcore*

.PHONY: all clean
