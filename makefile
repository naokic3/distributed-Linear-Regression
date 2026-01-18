FLAGS = -Wall
PTS = 100000
DIMS = 32

all: data client server
	./server

server: server.o networking.o algorithm.o process.o Data_Generate.o
	gcc -o server server.o networking.o algorithm.o process.o Data_Generate.o -lm

client: client.o networking.o algorithm.o process.o Data_Generate.o
	gcc -o client client.o networking.o algorithm.o process.o Data_Generate.o -lm

%.o: %.c project_headers.h
	gcc -c $<

generate: generate.o Data_Generate.o algorithm.o
	gcc $(FLAGS) -o generate generate.o Data_Generate.o algorithm.o -lm

data: generate
	./generate $(PTS) $(DIMS)
	cp data.txt ~/

clean:
	rm -f *.o server client generate data.txt
