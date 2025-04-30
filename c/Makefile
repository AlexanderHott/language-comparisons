.PHONY: all
all: mutability ownership

mutability: mutability.c
	gcc -O0 -std=c99 -Wcast-qual -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion mutability.c -o mutability

ownership: ownership.c
	gcc -O0 -std=c99 -Wcast-qual -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion ownership.c -o ownership
