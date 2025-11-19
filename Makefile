build:
	gcc -o tema1 UPDATE.c main.c -g -std=c99 -std=gnu99
run:
	./tema1
clean:
	rm tema1
valgrind:
	valgrind --leak-check=yes --track-origins=yes ./tema1 