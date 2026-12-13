CC = gcc
CFLAGS = -std=gnu17 -w
PROGRAMMI = des_con_cbc des_base

all: $(PROGRAMMI)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(PROGRAMMI)

.PHONY: all clean
