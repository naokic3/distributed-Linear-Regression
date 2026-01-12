compile: server.o
	gcc server.o -o server
run: compile
	./server
server.o: server.c
	gcc -c server.c
