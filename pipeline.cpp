#include "pipeline.h"
#include "redirection.h"
#include "utils.h"
#include <vector>
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <iostream>

using namespace std;



//finally, it executes builtin command directly else forks a child process to handle external commands with redirection.
//It suppots commands with pipes by setting up the necessary pipes between process.
void run_pipe(const string& pipelineCmd){
    vector<string> commands;
    size_t start = 0;
    size_t pos = 0;
    
    while((pos = pipelineCmd.find('|', start)) != string::npos){
        commands.push_back(trim(pipelineCmd.substr(start, pos - start)));
        start = pos + 1;
    }
    commands.push_back(trim(pipelineCmd.substr(start)));
    
    if(commands.size() < 2){
        cerr << "Invalid pipeline syntax" << endl;
        return;
    }
    
    int numCommands = commands.size();
    int pipefds[2 * (numCommands - 1)];
    
    for(int i = 0; i < numCommands - 1; i++){
        if(pipe(pipefds + i * 2) < 0){
            perror("pipe");
            return;
        }
    }
    
    vector<pid_t> pids;
    
    for(int i = 0; i < numCommands; i++){
        pid_t pid = fork();
        
        if(pid == 0){
            if(i > 0){
                if(dup2(pipefds[(i-1)*2], STDIN_FILENO) < 0){
                    perror("dup2");
                    exit(1);
                }
            }
            
            if(i < numCommands - 1){
                if(dup2(pipefds[i*2 + 1], STDOUT_FILENO) < 0){
                    perror("dup2");
                    exit(1);
                }
            }
            
            for(int j = 0; j < 2 * (numCommands - 1); j++){
                close(pipefds[j]);
            }
            
            vector<string> tokens = token_cmmnd(commands[i]);
            if(!tokens.empty()){
                vector<string> commandTokens;
                string ip_file, op_file;
                bool append = false;
                
                par_redir(tokens, commandTokens, ip_file, op_file, append);
                set_redir(ip_file, op_file, append);
                
                vector<char*> args;
                for(string& token : commandTokens){
                    args.push_back(&token[0]);
                }
                args.push_back(nullptr);
                
                execvp(args[0], args.data());
                perror(commandTokens[0].c_str());
            }
            exit(1);
        }else if(pid < 0){
            perror("fork");
            return;
        }
        
        pids.push_back(pid);
    }
    
    for(int i = 0; i < 2 * (numCommands - 1); i++){
        close(pipefds[i]);
    }
    
    for(pid_t pid : pids){
        int status;
        waitpid(pid, &status, 0);
    }
}