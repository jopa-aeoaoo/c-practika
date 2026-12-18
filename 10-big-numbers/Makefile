CC = gcc
CFLAGS = -std=c11 -Wall -Wextra

SRCS = src/main.c src/bignum.c src/fileio.c

bignum: $(SRCS) src/bignum.h src/fileio.h
	$(CC) $(CFLAGS) -o bignum $(SRCS)

clean:
	rm -f bignum out.txt
