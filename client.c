//will accept
void sighandler(int signo){
    if (signo == SIGINT){
        printf("client exiting.\n");
        //remove(WKP);
        exit(0);
    }

}
