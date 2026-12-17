CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -Wpedantic

all: dieroll

dieroll: dieroll.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f dieroll

.PHONY: all clean
