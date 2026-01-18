#include "utils.h"
#include <cstring>
#include <unistd.h>
#include <limits.h>
#include <iostream>
#include <termios.h>
#include <sys/ioctl.h>

using namespace std;

//This function tries remove whitespace characters from the beginning and end of a string.
string trim(const string& str){
    size_t start = str.find_first_not_of(" \t\n\r");
    if(start == string::npos) return "";
    
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}


// This function split a command into individual tokens.
// The function collects characters into tokens until it encounter whitespac stores completed tokens in a vector.
vector<string> token_cmmnd(const string& input){
    vector<string> tokens;
    string token = "";
    bool in_q = false;
    char q_ch = '\0';
    
    for (size_t i = 0; i < input.length(); i++){
        char c = input[i];
        
        if(!in_q && (c == '"' || c == '\'')){
            in_q = true;
            q_ch = c;
        }else if(in_q && c == q_ch){
            in_q = false;
            q_ch = '\0';
        }else if(!in_q && (c == ' ' || c == '\t')){
            if(!token.empty()){
                tokens.push_back(token);
                token = "";
            }
        }else{
            token += c;
        }
    }
    
    if(!token.empty()){
        tokens.push_back(token);
    }
    return tokens;
}

//This function splits a string of commands separated by semicolons into individual commands.
//It trims whitespace from each command and ignores empty commands.
//It returns a vector of cleaned commands.

vector<string> semicol_split(const string& input){
    vector<string> commands;
    size_t start = 0;
    size_t pos = 0;
    
    while ((pos = input.find(';', start)) != string::npos){
        string command = trim(input.substr(start, pos - start));
        if(!command.empty()){
            commands.push_back(command);
        }
        start = pos + 1;
    }
    
    string lastCmd = trim(input.substr(start));
    if(!lastCmd.empty()){
        commands.push_back(lastCmd);
    }
    
    return commands;
}

//This function retrieves the current working directory and formats it for display in the shell .
//If the current directory is the user's home directory, it returns "~".
//Otherwise, it returns the full current directory path.
string disp_path(){
    char cwd[PATH_MAX];
    if(getcwd(cwd, sizeof(cwd)) != nullptr){
        string curr = cwd;
        if(curr == dir_home){
            return "~";
        }else if(curr.find(dir_home) == 0 && curr[dir_home.length()] == '/'){
            return "~" + curr.substr(dir_home.length());
        }
        return curr;
    }
    return "~";
}


//This function constructs the string for shell prompt.
//It includes the username hostname and current directory path.
string getPrompt(){
    string displayPath = disp_path();
    return "<" + username + "@" + hostname + ":" + displayPath + "> ";
}

//This function displays the shell prompt and flushes the output to ensure it appears immediately.
void dist_prom(){
    cout << getPrompt();
    cout.flush();
}


bool isBackgroundCommand(vector<string>& tokens){
    if(!tokens.empty() && tokens.back() == "&"){
        tokens.pop_back();
        return true;
    }
    return false;
}

//This function reads a line of input from the user after displaying the shell prompt.
// It returns true if input was successfully read else false.
bool getip_hist(string& input){
    dist_prom();
    return static_cast<bool>(getline(cin, input));
}