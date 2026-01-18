#include "signals.h"
#include <signal.h>
#include <unistd.h>
#include <iostream>

using namespace std;

void sigint_handler(int sig) {}
void sigtstp_handler(int sig){}


//This code sets up our custom signal handlers for the shell. 
//It configures the SIGINT Ctrl+C and SIGTSTP Ctrl+Z signals to use empty handler functions, effectively ignoring them in the shell process.

void setup_signal_handlers(){
    struct sigaction sa;
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa, NULL);
    sa.sa_handler = sigtstp_handler;
    sigaction(SIGTSTP, &sa, NULL);
    signal(SIGQUIT, SIG_IGN);
}