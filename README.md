POSIX SHELL IMPLEMENTATION

I have tried to execute a posix shell application in C++.
It includes various functionalities such as built-in commands,redirection functionality,pipelines, signal handling,autocompletion and command history.


The project consists of the following files:

1) shell.cpp : It initializes the shell environment.
2) builtins.cpp: Implements built-in shell commands like "cd" and "exit".
3) builtins.h**: Header file declaring functions and constants for builtins.
4) redirection.cpp: Manages the logic for input (<) and output (>, >>) redirection.
5) redirection.h: Header file declaring functions and types for redirection.
6) pipeline.cpp:  Handles the execution of command sequences connected by pipes (|).
7) pipeline.h: Header file declaring functions and types for pipelines.
8) signals.cpp: Manages signal handling for the shell.
9) signals.h: Header file declaring functions and constants for signal management.
10) autocomplete.cpp: Implements command-line autocompletion features.
11) autocomplete.h: Header file declaring functions and types for autocompletion.
12) history.cpp: Manages command history for the shell.
13) history.h: Header file declaring functions and types for command history.
14) utils.cpp: Contains utility functions that support various functionalities of the shell.
15) utils.h: Header file declaring utility functions and constants.
16) Makefile: Contains build instructions for compiling the source files into an executable.

Commmand line instruction to run the project :-

1. Run `make` to compile the project.
2. Execute the shell using `./shell`.

Once the shell is running,you can use built-in commands,redirect  and utilize pipelines. 
You can also take advantage of command history and autocompletion features to enhance your command-line experience.

