#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <unistd.h>
#include <pwd.h>
#include <sys/wait.h>
#include <limits.h>
#include <cstdio>
#include <sys/stat.h>
#include <dirent.h>
#include <fcntl.h>
#include <signal.h>
#include <algorithm>
#include <termios.h>
#include <sys/ioctl.h>

#include "builtins.h"
#include "redirection.h"
#include "pipeline.h"
#include "signals.h"
#include "autocomplete.h"
#include "history.h"
#include "utils.h"

using namespace std;

string dir_home;
string username;
string hostname;
vector<pid_t> backgroundProcesses;

//the function tries to initialize the shell environment.
//It gets the current user's username and home directory, as well as the system's hostname. 

void initShell(){
    struct passwd *pw = getpwuid(getuid());
    if(pw != nullptr){
        username = pw->pw_name;
        dir_home = pw->pw_dir;
    }else{
        username = "unknown";
        dir_home = "/";
    }
    
    char hostBuffer[HOST_NAME_MAX];
    if(gethostname(hostBuffer, HOST_NAME_MAX) == 0){
        hostname = hostBuffer;
    }else{
        hostname = "localhost";
    }
    
    chdir(dir_home.c_str());
    
    init_his();
    setup_signal_handlers();
}

void cleanupBackground(){
    for (auto it = backgroundProcesses.begin(); it != backgroundProcesses.end();){
        int status;
        pid_t result = waitpid(*it, &status, WNOHANG);
        if(result > 0){
            it = backgroundProcesses.erase(it);
        }else{
            ++it;
        }
    }
}


//This code runs a program that handles input/output redirecton and background executions. 
//it forks a child process to execute the command with the specified redirections and background settings.

void executeExternalWithRedirection(const vector<string>& commandTokens, bool background, 
                                   const string& ip_file, const string& op_file, bool append){
    
    vector<char*> args;
    for (const string& token : commandTokens){
        args.push_back(const_cast<char*>(token.c_str()));
    }
    args.push_back(nullptr);
    
    pid_t pid = fork();
    
    if(pid == 0){
        if(!set_redir(ip_file,op_file,append)){
            exit(1);
        }
        execvp(args[0], args.data());
        perror(commandTokens[0].c_str());
        exit(1);
    }else if(pid > 0){
        if(background){
            cout << "[" << pid << "]" << endl;
            backgroundProcesses.push_back(pid);
        }else{
            int status;
            waitpid(pid, &status, 0);
        }
    }else{
        perror("fork");
    }
}

void executeExternal(vector<string>& tokens, bool background){
    vector<string> commandTokens;
    string ip_file, op_file;
    bool append = false;
    
    if(!par_redir(tokens, commandTokens, ip_file, op_file, append)){
        return;
    }
    
    executeExternalWithRedirection(commandTokens, background, ip_file, op_file, append);
}


//This function try to processes a user command in order to determine how to execute that.
//It first checks for and handles piped commands then convert the command into tokens forexecution and redirection.
//finally, it executes builtin command directly else forks a child process to handle external commands with redirection.
void executeCommand(const string& cmdStr){
    string trimmedCmd = trim(cmdStr);
    if(trimmedCmd.empty()){
        return;
    }
    add_his(trimmedCmd);
    if(trimmedCmd.find('|') != string::npos){
        run_pipe(trimmedCmd);
        return;
    }
    vector<string> tokens = token_cmmnd(trimmedCmd);
    if(tokens.empty()){
        return;
    }
    
    bool background = isBackgroundCommand(tokens);
    if(tokens.empty()){
        return;
    }
    vector<string> commandTokens;
    string ip_file, op_file;
    bool append = false;
    
    if(!par_redir(tokens, commandTokens, ip_file, op_file, append))return;
    
    if(commandTokens.empty())return;
    
    string command = commandTokens[0];
    
    bool hasRedirection = !ip_file.empty() || !op_file.empty();
    
    if(command == "exit"){
        cout << "Goodbye!" << endl;
        exit(0);
    }else if(command == "pwd"){
        if(hasRedirection){
            pid_t pid = fork();
            if(pid == 0){
                if(!set_redir(ip_file, op_file, append)){
                    exit(1);
                }
                run_pwd();
                exit(0);
            }else if(pid > 0){
                int status;
                waitpid(pid, &status, 0);
            }else{
                perror("fork");
            }
        }else{
            run_pwd();
        }
    }else if(command == "echo"){
        if(hasRedirection){
            pid_t pid = fork();
            if(pid == 0){
                if(!set_redir(ip_file, op_file, append)){
                    exit(1);
                }
                run_echo(commandTokens);
                exit(0);
            }else if(pid > 0){
                int status;
                waitpid(pid, &status, 0);
            }else{
                perror("fork");
            }
        }else{
            run_echo(commandTokens);
        }
    }else if(command == "cd"){
        if(hasRedirection){
            cout << "cd: cannot redirect" << endl;
            return;
        }
        run_cd(commandTokens);
    }else if(command == "ls"){
        if(hasRedirection){
            pid_t pid = fork();
            if(pid == 0){
                if(!set_redir(ip_file, op_file, append)){
                    exit(1);
                }
                run_ls(commandTokens);
                exit(0);
            }else if(pid > 0){
                int status;
                waitpid(pid, &status, 0);
            }else{
                perror("fork");
            }
        }else{
            run_ls(commandTokens);
        }
    }else if(command == "pinfo"){
        if(hasRedirection){
            pid_t pid = fork();
            if(pid == 0){
                if(!set_redir(ip_file, op_file, append)){
                    exit(1);
                }
                run_pinfo(commandTokens);
                exit(0);
            }else if(pid > 0){
                int status;
                waitpid(pid, &status, 0);
            }else{
                perror("fork");
            }
        }else{
            run_pinfo(commandTokens);
        }
    }else if(command == "search"){
        if(hasRedirection){
            pid_t pid = fork();
            if(pid == 0){
                if(!set_redir(ip_file, op_file, append)){
                    exit(1);
                }
                run_sea(commandTokens);
                exit(0);
            }else if(pid > 0){
                int status;
                waitpid(pid, &status, 0);
            }else{
                perror("fork");
            }
        }else{
            run_sea(commandTokens);
        }
    }else if(command == "history"){
        if(hasRedirection){
            pid_t pid = fork();
            if(pid == 0){
                if(!set_redir(ip_file, op_file, append)){
                    exit(1);
                }
                run_his(commandTokens);
                exit(0);
            }else if(pid > 0){
                int status;
                waitpid(pid, &status, 0);
            }else{
                perror("fork");
            }
        }else{
            run_his(commandTokens);
        }
    }else{
        executeExternalWithRedirection(commandTokens, background, ip_file, op_file, append);
    }
}

//This function provides tab based autocompletion.
// it performs up/down arrow key navigation through command history, and handles special control characters like Ctrl+C and Ctrl+D. 


bool getip_hist_autocmp(string& input){
    struct termios orig_termios;
    tcgetattr(STDIN_FILENO, &orig_termios);
    
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    
    input = "";
    string currentInput = "";
    int ind_his = -1;
    char c;
    
    while (true){
        c = getchar();
        
        if(c == '\n' || c == '\r'){
            cout << endl;
            tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
            input = currentInput;
            return true;
        }else if(c == '\t'){
            string originalInput = currentInput;
            string completed = autocomplete(currentInput);
            
            if(completed != originalInput){
                cout << "\r";
                cout << getPrompt();
                cout << completed;
                cout.flush();
                currentInput = completed;
            }else{
                cout<<getPrompt();
                cout<<currentInput;
                cout.flush();
            }
        }else if(c == 127 || c == 8){
            if(!currentInput.empty()){
                currentInput.pop_back();
                cout << "\b \b";
                cout.flush();
                ind_his = -1;
            }
        }else if(c == 27){
            char seq1 = getchar();
            char seq2 = getchar();
            
            if(seq1 == '['){
                if(seq2 == 'A'){
                    string histCmd = his_prevcomd_list(ind_his);
                    if(!histCmd.empty()){
                        cout << "\r";
                        cout << getPrompt();
                        cout << string(currentInput.length(), ' ');
                        cout << "\r";
                        cout << getPrompt();
                        cout << histCmd;
                        cout.flush();
                        currentInput = histCmd;
                    }
                }else if(seq2 == 'B'){
                    string histCmd = his_upcomd_list(ind_his);
                    cout << "\r";
                    cout << getPrompt();
                    cout << string(currentInput.length(), ' ');
                    cout << "\r";
                    cout << getPrompt();
                    cout << histCmd;
                    cout.flush();
                    currentInput = histCmd;
                }
            }
        }else if(c == 4){
            tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
            return false;
        }else if(c == 3){
            cout << "^C" << endl;
            currentInput = "";
            ind_his = -1;
            tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
            return true;
        }else if(c >= 32 && c <= 126){
            currentInput += c;
            cout << c;
            cout.flush();
            ind_his = -1;
        }
    }
}

int main(){
    initShell();
    
    cout << "Your POSIX Shell started successfully!" << endl;
    
    
    string input;
    
    while (true){
        cleanupBackground();
        
        cout << getPrompt();
        cout.flush();
        
        if(!getip_hist_autocmp(input)){
            cout<<endl<<"Thanks for using my shell"<<endl;
            break;
        }
        
        if(trim(input).empty()){
            continue;
        }
        
        vector<string> commands = semicol_split(input);
        for (const string& cmd : commands){
            executeCommand(cmd);
        }
    }
    
    return 0;
}