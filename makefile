addecho: addecho.c
	gcc -Wall -Werror -g addecho.c -o addecho -fsanitize=address

clean:
	rm addecho a.out
