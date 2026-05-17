CC = gcc
CFLAGS = -Wall -Wextra

all: crash_diag sleep_correct rt_pubsub task10_var1

crash_diag: crash_diag.c
	$(CC) -Wall -Wextra -O0 -g -fno-omit-frame-pointer -no-pie crash_diag.c -o crash_diag

sleep_correct: sleep_correct.c
	$(CC) $(CFLAGS) -O2 sleep_correct.c -o sleep_correct

rt_pubsub: rt_pubsub.c
	$(CC) $(CFLAGS) -O2 rt_pubsub.c -o rt_pubsub

task10_var1: task10_var1.c
	$(CC) $(CFLAGS) task10_var1.c -o task10_var1

clean:
	rm -f crash_diag sleep_correct rt_pubsub task10_var1

.PHONY: all clean
