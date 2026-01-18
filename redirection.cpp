#include "redirection.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <iostream>

using namespace std;


//This function parses a list of command tokens to identify input and output redirection and their filenames.
bool par_redir(const vector<string>& tokens,vector<string>& commandTokens,string& ip_file, string& op_file,
                     bool& append){
    commandTokens.clear();
    ip_file.clear();
    op_file.clear();
    append = false;
    
    enum State { NORMAL, INPUT_REDIR,OUTPUT_REDIR,APPEND_REDIR};
    State state = NORMAL;
    
    for(const auto& token : tokens){
        if(state == NORMAL) {
            if(token == "<"){
                state = INPUT_REDIR;
            }else if(token == ">"){
                state = OUTPUT_REDIR;
            }else if(token == ">>"){
                state = APPEND_REDIR;
            }else {
                commandTokens.push_back(token);
            }
        } else {
            if(state == INPUT_REDIR){
                ip_file = token;
            }else if(state == OUTPUT_REDIR){
                op_file = token;
            }else if(state == APPEND_REDIR){
                op_file = token;
                append = true;
            }
            state = NORMAL;
        }
    }
    
    if(state != NORMAL){
        cerr<<"Syntax error: redirection without filename"<<endl;
        return false;
    }
    
    return true;
}


//This function sets up input and output redirection based on the provided names of files.
//It opens the specified files and redirects the standard input/output file descriptors accordingly.
//It returns true if the redirection was successful else false.
bool set_redir(const string& ip_file,const string& op_file,bool append){
    if(!ip_file.empty()){
        int fd = open(ip_file.c_str(), O_RDONLY);
        if(fd < 0){
            perror(("open: " + ip_file).c_str());
            return false;
        }
        if(dup2(fd, STDIN_FILENO) < 0){
            perror("dup2");
            close(fd);
            return false;
        }
        close(fd);
    }
    
    if(!op_file.empty()){
        int flags = O_WRONLY | O_CREAT;
        flags |= append ? O_APPEND : O_TRUNC;
        
        int fd = open(op_file.c_str(), flags, 0644);
        if(fd < 0) {
            perror(("open: "+op_file).c_str());
            return false;
        }
        if(dup2(fd, STDOUT_FILENO) < 0) {
            perror("dup2");
            close(fd);
            return false;
        }
        close(fd);
    }
    return true;
}