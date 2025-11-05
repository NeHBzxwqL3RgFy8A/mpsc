CC = gcc
CFLAGS = -Wall -Wextra -O2 -fPIC
AR = ar
ARFLAGS = rcs

SRC = buffer.c
OBJ = $(SRC:.c=.o)

STATIC_LIB = libbuffer.a
SHARED_LIB = libbuffer.so

all: $(STATIC_LIB) $(SHARED_LIB)

%.o: %.c buffer.h
	$(CC) $(CFLAGS) -c $< -o $@

$(STATIC_LIB): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

$(SHARED_LIB): $(OBJ)
	$(CC) -shared -o $@ $^

clean:
	rm -f $(OBJ) $(STATIC_LIB) $(SHARED_LIB)
