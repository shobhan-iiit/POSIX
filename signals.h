#ifndef SIGNALS_H
#define SIGNALS_H

void setup_signal_handlers();
void sigint_handler(int sig);
void sigtstp_handler(int sig);

#endif