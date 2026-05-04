CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude

SRCS    = src/main.c src/algorithms.c src/scheduler.c src/metrics.c
OBJS    = $(SRCS:.c=.o)
TARGET  = scheduler

# ---- Default target ----
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

src/%.o: src/%.c include/process.h include/scheduler.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
