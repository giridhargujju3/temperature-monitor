CC = gcc
CFLAGS = -Wall -Wextra -std=c11

run: main.c temperature.c temperature.h
	$(CC) $(CFLAGS) main.c temperature.c -o monitor
	./monitor

test: tests/test_temperature.c temperature.c temperature.h
	$(CC) $(CFLAGS) tests/test_temperature.c temperature.c -o test_monitor
	./test_monitor

clean:
	rm -f monitor test_monitor
