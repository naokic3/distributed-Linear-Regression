all: server client
FLAGS = -Wall
PTS = 1000000
DIMS = 32 
DATANAME = data.txt

server: server.o networking.o algorithm.o
  gcc -o server server.o networking.o algorithm.o -lm

client: client.o networking.o algorithm.o
  gcc -o client client.o networking.o algorithm.o -lm

%.o: %.c project_headers.h
  gcc -c $<

data: Data_Generate.c algorithm.c
  gcc $(FLAGS) Data_Generate.c algorithm.c -o generated -lm
  ./generated $(PTS) $(DIMS) $(DATANAME)
    
process: process.c algorithm.c
  gcc $(FLAGS) process.c algorithm.c -o process -lm
  
clean:
  rm -f *.o server client generated process
