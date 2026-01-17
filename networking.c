#include "Data_Generate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#define socketbuffer 212992
/*Create and bind a socket.
* Place the socket in a listening state.
* returns the socket descriptor
*/
int server_setup() {
  int clientd;//store the socket descriptor here

  //this code should get around the address in use error

  //bind the socket to address and port
  struct addrinfo * hints, * results;//results is allocated in getaddrinfo
  hints = calloc(1,sizeof(struct addrinfo));
  hints->ai_family = AF_INET;
  hints->ai_socktype = SOCK_STREAM; //TCP socket
  hints->ai_flags = AI_PASSIVE; //only needed on server

  int s = getaddrinfo(NULL, "9848", hints, &results);  //Server sets node to NULL
  if(s != 0){
    err(-1,"get addrinfo error");
  }

  //create socket
  clientd = socket(results->ai_family, results->ai_socktype, results->ai_protocol);
  err(clientd,"socket creation error");


  int yes = 1;
  setsockopt(clientd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)); 
  setsockopt(clientd, SOL_SOCKET, SO_REUSEPORT, &yes, sizeof(yes));
  //int sockOpt =  setsockopt(clientd, IPPROTO_TCP, TCP_NODELAY, &yes, sizeof(yes));
  //err(sockOpt,"sockopt  error");
  int bufSize = socketbuffer;
  setsockopt(clientd, SOL_SOCKET, SO_RCVBUF, &bufSize, sizeof(bufSize));
  setsockopt(clientd, SOL_SOCKET, SO_SNDBUF, &bufSize, sizeof(bufSize)); //changing socket buffer sizes

  int binded = bind(clientd, results->ai_addr, results->ai_addrlen);
  err(binded, "bind err");
  int listening = listen(clientd,150);
  err(listening,"listen error");

  //set socket to listen state


  //free the structs used by getaddrinfo
  free(hints);
  freeaddrinfo(results);

  return clientd;
}

/*Accept a connection from a client
 *return the socket descriptor for the new socket connected to the client
 *blocks until connection is made.
 */
int server_tcp_handshake(int listen_socket){
  int client_socket;
  struct sockaddr_storage client_address;
  socklen_t socketsize;

  socketsize = sizeof(client_address);

  client_socket = accept(listen_socket, (struct sockaddr *) &client_address,&socketsize);
  err(client_socket,"accept error");
  int bufSize = socketbuffer;
  setsockopt(client_socket, SOL_SOCKET, SO_RCVBUF, &bufSize, sizeof(bufSize));
  setsockopt(client_socket, SOL_SOCKET, SO_SNDBUF, &bufSize, sizeof(bufSize));
  int flag = 1;
  //setsockopt(client_socket, IPPROTO_TCP, TCP_NODELAY, &flag, sizeof(flag));
  //accept() the client connection
  return client_socket;
}


/*Connect to the server
 *return the to_server socket descriptor
 *blocks until connection is made.*/
int client_tcp_handshake(char * server_address) {

  //getaddrinfo
  struct addrinfo * hints, * results;

  hints = calloc(1,sizeof(struct addrinfo));
  hints->ai_family = AF_INET;
  hints->ai_socktype = SOCK_STREAM;


  int a = getaddrinfo(server_address, "9848", hints, &results);
  if(a != 0){
    err(-1,"getaddrinfo error");
  }
  int serverd;//socket descriptor here
  serverd = socket(results ->ai_family,results->ai_socktype, results->ai_protocol);
  int flag = 1;
  //setsockopt(serverd, IPPROTO_TCP, TCP_NODELAY, &flag, sizeof(flag));
  //err(serverd,"socket creation error client side");
  int conn = connect(serverd,results->ai_addr,results->ai_addrlen);
  err(conn,"connection error client side");
  int bufSize = socketbuffer;
  setsockopt(serverd, SOL_SOCKET, SO_RCVBUF, &bufSize, sizeof(bufSize));
  setsockopt(serverd, SOL_SOCKET, SO_SNDBUF, &bufSize, sizeof(bufSize));

  free(hints);
  freeaddrinfo(results);

  return serverd;
}


void err(int i, char*message){
  if(i < 0){
	  printf("Error: %s - %s\n",message, strerror(errno));
  	exit(1);
  }
}
