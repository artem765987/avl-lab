avlset: main.c
	gcc -std=c11 -O2 -Wall -Wextra main.c -o avlset

.PHONY: clean
clean:
	rm -f avlset
