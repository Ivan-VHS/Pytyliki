CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror

.PHONY: test clean
test: test_agency
	./test_agency

test_agency: pytyliki_agency.c test_agency.c pytyliki_agency.h
	$(CC) $(CFLAGS) -I. pytyliki_agency.c test_agency.c -o $@

clean:
	rm -f test_agency
