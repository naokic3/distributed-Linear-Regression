//will be the main server for the distributed computing. Will also macro to ssh into other pcs.
int main(int argc, char *argv[] ) {
  int listen_socket = server_setup();
  signal(SIGINT, sighandler);

  //
  while(1){
    int client_socket = server_tcp_handshake(listen_socket);
