all: server client

server: server.o networking.o algorithm.o
	gcc -o server server.o networking.o algorithm.o -lm

client: client.o networking.o algorithm.o
	gcc -o client client.o networking.o algorithm.o -lm

%.o: %.c project_headers.h
	gcc -c $<

clean:
	rm -f *.o server client
