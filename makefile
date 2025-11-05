CC = gcc
CFLAGS = -Wall -Wextra -O2 -fPIC
AR = ar
ARFLAGS = rcs

SRC = buffer_parallel.c
TARG = $(SRC:.c=)
OBJ = $(SRC:.c=.o) buffer.o

default: clean all

all: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARG)

buffer_basic.o: $(SRC)
	$(CC) $(CFLAGS) -c $< -o $@

buffer.o: buffer/buffer.c buffer/buffer.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
