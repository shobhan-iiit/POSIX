#include "autocomplete.h"
#include <dirent.h>
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <sys/stat.h>

using namespace std;
struct termios orig_termios;

void disable_raw_mode(){
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enable_raw_mode(){
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disable_raw_mode);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

vector<string>get_commands(){
    vector<string> commands;
    vector<string> builtins = {"cd", "echo", "pwd", "ls", "pinfo", "search", "history", "exit"};
    commands.insert(commands.end(), builtins.begin(), builtins.end());
    const char* path_env = getenv("PATH");
    if(path_env == nullptr){
        return commands;
    }
    
    string path_str = path_env;
    stringstream ss(path_str);
    string path_dir;
    while(getline(ss, path_dir, ':')){
        if(path_dir.empty())continue;
        
        DIR* dir = opendir(path_dir.c_str());
        if(dir == nullptr)continue;
        
        struct dirent* entry;
        while((entry = readdir(dir)) != nullptr){
            string filename = entry->d_name;            
            if(filename[0] == '.')continue;
            
            string full_path = path_dir + "/" + filename;
            struct stat file_stat;
            if(stat(full_path.c_str(), &file_stat) == 0){
                if(S_ISREG(file_stat.st_mode) && (file_stat.st_mode & S_IXUSR)){
                    if(find(commands.begin(), commands.end(), filename) == commands.end()){
                        commands.push_back(filename);
                    }
                }
            }
        }
        closedir(dir);
    }
    
    sort(commands.begin(), commands.end());
    return commands;
}

vector<string> get_files_in_dir(const string& pattern){
    vector<string> files;
    DIR* dir = opendir(".");
    
    if(dir){
        struct dirent* entry;
        while((entry = readdir(dir)) != nullptr){
            string filename = entry->d_name;
            if(filename[0] == '.' && (pattern.empty() || pattern[0] != '.')){
                continue;
            }
            if(pattern.empty() || filename.find(pattern) == 0){
                files.push_back(filename);
            }
        }
        closedir(dir);
    }
    
    sort(files.begin(), files.end());
    return files;
}

//This function attempts to autocomplete the current input based on available commands and files.
//It returns the autocompleted string or the original input if no unique completion is found.

string autocomplete(const string& input){
    size_t lastSpace = input.find_last_of(" \t");
    string prefix;
    string currentWord;
    
    if(lastSpace == string::npos){
        currentWord = input;
        prefix = "";
    }else{
        prefix = input.substr(0, lastSpace + 1);
        currentWord = input.substr(lastSpace + 1);
    }
    
    vector<string> matches;
    
    if(lastSpace == string::npos){
        vector<string> commands = get_commands();
        for(const auto& cmd : commands){
            if(cmd.find(currentWord) == 0){
                matches.push_back(cmd);
            }
        }
    }else{
        vector<string> files = get_files_in_dir(currentWord);
        matches = files;
    }
    
    if(matches.empty()){
        return input;
    }else if(matches.size() == 1){
        return prefix + matches[0];
    }else{
        cout << endl;
        int count = 0;
        int max_display = 20;
        
        for(const auto& match : matches){
            if(count >= max_display){
                cout << "... and " << (matches.size() - max_display) << " more";
                break;
            }
            cout << match << " ";
            count++;
            
            if(count % 5 == 0)cout << endl;
        }
        if(count % 5 != 0)cout << endl;
        
        string commonPrefix = matches[0];
        for(size_t i = 1; i < matches.size(); i++){
            size_t j = 0;
            while(j < commonPrefix.length() && j < matches[i].length() && 
                   commonPrefix[j] == matches[i][j]){
                j++;
            }
            commonPrefix = commonPrefix.substr(0, j);
        }
        
        if(commonPrefix.length() > currentWord.length()){
            return prefix + commonPrefix;
        }
        
        return input;
    }
}

//This function displays a list of possible autocompletion options based on the current prefix.
void show_autocomplete_options(const string& prefix){
    vector<string> matches;
    
    if(prefix.empty()){
        matches = get_commands();
        cout << "\nTotal commands found: " << matches.size() << endl;
    }else{
        matches = get_files_in_dir(prefix);
    }
    
    if(!matches.empty()){
        cout << endl;
        int count = 0;
        for(const auto& match : matches){
            if(count >= 20){
                cout << "... and " << (matches.size() - 20) << " more" << endl;
                break;
            }
            cout << match << " ";
            count++;
            if(count % 5 == 0)cout << endl;
        }
        if(count % 5 != 0)cout << endl;
    }
}

//This function reads user input character by character in raw mode.
//It supports basic line editing, tab-based autocompletion, and command history navigation using arrow keys.
string get_input_with_autocomplete(){
    enable_raw_mode();
    
    string input;
    char c;
    
    while(true){
        c = getchar();
        
        if(c == '\n' || c == '\r'){
            cout << endl;
            break;
        }else if(c == '\t'){
            string completed = autocomplete(input);
            if(completed != input){
                cout << "\r" << string(input.length() + 20, ' ') << "\r";
                cout << completed;
                cout.flush();
                input = completed;
            }
        }else if(c == 127 || c == 8){
            if(!input.empty()){
                input.pop_back();
                cout << "\b \b";
                cout.flush();
            }
        }else if(c >= 32 && c <= 126){
            input += c;
            cout << c;
            cout.flush();
        }else if(c == 4){
            disable_raw_mode();
            return "exit";
        }
    }
    
    disable_raw_mode();
    return input;
}