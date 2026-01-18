#include "builtins.h"
#include "utils.h"
#include <iostream>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <pwd.h>
#include <cstdio>
#include <algorithm>

using namespace std;
string dir_prev = "";

void run_pwd(){
    char cwd[PATH_MAX];
    if(getcwd(cwd,sizeof(cwd)) !=nullptr){
        cout<<cwd<<endl;
    }else{
        perror("pwd");
    }
}
void run_echo(const vector<string>& tokens){
    for(size_t i = 1; i < tokens.size(); i++){
        cout<<tokens[i];
        if(i< tokens.size() - 1){
            cout<< " ";
        }
    }
    cout<<endl;
}
void run_cd(const vector<string>&tokens){
    string tar_dir;
    if(tokens.size()>2){
        cout<<"Invalid arguments"<<endl;
        return;
    }
    char path_curr[PATH_MAX];
    if(getcwd(path_curr, sizeof(path_curr)) == nullptr){
        perror("cd");
        return;
    }
    string curr_dire = path_curr;
    
    if(tokens.size() == 1){ 
        tar_dir = dir_home;
    }else{
        string arg = tokens[1];
        
        if(arg == "~"){
            tar_dir = dir_home;
        }else if (arg == "."){
            return; 
        }else if (arg == ".."){
            string curre = curr_dire;
            size_t lst_slash = curre.find_last_of('/');
            if (lst_slash != string::npos && lst_slash != 0){
                tar_dir = curre.substr(0,lst_slash);
            }else if(lst_slash== 0){
                tar_dir = "/";
            }else{
                tar_dir = "/";
            }
        } 
        else if(arg == "-"){
            if(dir_prev.empty()){
                cout<<"Oldpwd not set"<<endl;
                return;
            }
            tar_dir = dir_prev;
            cout << tar_dir << endl;
        }else{
            if(arg[0]== '/'){
                tar_dir = arg;
            }else if(arg[0] =='~' && (arg.length() == 1 || arg[1] == '/')){
                if(arg.length()== 1){
                    tar_dir = dir_home;
                }else{
                    tar_dir=dir_home+arg.substr(1);
                }
            }else{
                tar_dir = curr_dire + "/" + arg;
            }
        }
    }
    if(chdir(tar_dir.c_str()) != 0){
        perror("cd");
        return;
    }
    dir_prev = curr_dire;
}

void run_ls(const vector<string>& tokens){
    bool showAll = false;
    bool long_for =false;
    vector<string> paths;
    
    for (size_t i = 1;i < tokens.size();i++){
        string arg = tokens[i];
        if(arg[0] == '-'){
            for (size_t j = 1;j < arg.length();j++){
                if(arg[j] =='a'){
                    showAll = true;
                }else if(arg[j] == 'l'){
                    long_for = true;
                }
            }
        }else{
            paths.push_back(arg);
        }
    }
    
    if(paths.empty()){
        paths.push_back(".");
    }
    
    for(const string& path : paths){
        string act_path = path;
        
        if(path == "~"){
            act_path = dir_home;
        }else if(path == ".."){
            act_path = "..";
        }else if(path == "."){
            act_path = ".";
        } 
        else if(path[0] == '~' && path[1] == '/'){
            act_path = dir_home + path.substr(1);
        }
        
        DIR* dir = opendir(act_path.c_str());
        if(dir == nullptr){
            perror(("ls: " + path).c_str());
            continue;
        }
        vector<string> entries;
        struct dirent* entry;
        
        while((entry = readdir(dir)) != nullptr){
            string name =entry->d_name;
            
            if(!showAll && name[0] == '.'){
                continue;
            }            
            entries.push_back(name);
        }
        closedir(dir);       
        sort(entries.begin(),entries.end());
        
        for(const string& entry_nm : entries){
            if(long_for){
                string fullPath = act_path + "/" + entry_nm;
                struct stat st;
                
                if(stat(fullPath.c_str(), &st) == 0){
                    cout<<(S_ISDIR(st.st_mode) ? "d" : "-");
                    cout<<(st.st_mode & S_IRUSR ? "r" : "-");
                    cout<<(st.st_mode & S_IWUSR ? "w" : "-");
                    cout<<(st.st_mode & S_IXUSR ? "x" : "-");
                    cout<<(st.st_mode & S_IRGRP ? "r" : "-");
                    cout<<(st.st_mode & S_IWGRP ? "w" : "-");
                    cout<<(st.st_mode & S_IXGRP ? "x" : "-");
                    cout<<(st.st_mode & S_IROTH ? "r" : "-");
                    cout<<(st.st_mode & S_IWOTH ? "w" : "-");
                    cout<<(st.st_mode & S_IXOTH ? "x" : "-");
                    
                    cout<<" "<< st.st_nlink;
                    cout<<" "<< st.st_uid;
                    cout<<" "<< st.st_gid;
                    cout<<" "<< st.st_size;
                    cout<<" "<< entry_nm << endl;
                }else{
                    cout<<entry_nm<<endl;
                }
            }else{
                cout<<entry_nm<<endl;
            }
        }
    }
}

void run_pinfo(const vector<string>& tokens) {
    pid_t pid;
    if(tokens.size()==1){
        pid = getpid();
    }else if(tokens.size() == 2){
        pid = stoi(tokens[1]);
    }else{
        cout<<"pinfo: too many arguments"<<endl;
        return;
    }
    
    string statFile = "/proc/" + to_string(pid) + "/stat";
    FILE* file = fopen(statFile.c_str(), "r");
    if(!file){
        perror("pinfo");
        return;
    }
    
    char state;
    long vmsize;
    char comm[256];
    
    fscanf(file, "%*d %s %c %*d %*d %*d %*d %*d %*u %*lu %*lu %*lu %*lu %*lu %*lu %*ld %*ld %*ld %*ld %*ld %*ld %*llu %ld", 
           comm, &state, &vmsize);
    fclose(file);
    
    pid_t fgpid = tcgetpgrp(STDIN_FILENO);
    bool is_fgp =(pid == fgpid);
    
    cout<<"process status -- "<<state;
    if(is_fgp)cout << "+";
    cout<<endl;
    
    cout<<"memory -- "<<vmsize<<endl;
    
    string exe_pat ="/proc/" + to_string(pid) + "/exe";
    char link_pat[PATH_MAX];
    ssize_t len = readlink(exe_pat.c_str(),link_pat,sizeof(link_pat)-1);
    if(len != -1){
        link_pat[len] = '\0';
        string execPath = link_pat;        
        if(execPath.find(dir_home) == 0){
            execPath ="~" + execPath.substr(dir_home.length());
        }
        cout<<"executing path -- "<<execPath<<endl;
    }else {
        cout<<"execute path -- {{{unknown}}}"<<endl;
    }
}

bool fun_sea_recu(const string& path_curr, const string& target){
    DIR* dir = opendir(path_curr.c_str());
    if(!dir)return false;
    
    struct dirent* entry;
    while((entry = readdir(dir)) !=nullptr){
        string name = entry->d_name;
        
        if(name == "." || name == "..")continue;
        
        string fullPath = path_curr + "/" + name;        
        if(name == target){
            closedir(dir);
            return true;
        }
        
        struct stat st;
        if(stat(fullPath.c_str(),&st) == 0 && S_ISDIR(st.st_mode)){
            if(fun_sea_recu(fullPath,target)){
                closedir(dir);
                return true;
            }
        }
    }    
    closedir(dir);
    return false;
}

void run_sea(const vector<string>& tokens){
    if(tokens.size() != 2){
        cout<<"search: usage: search <filename>"<<endl;
        return;
    }
    
    string filename = tokens[1];
    bool found = false;
    
    char cwd[PATH_MAX];
    if(getcwd(cwd, sizeof(cwd)) != nullptr){
        found = fun_sea_recu(string(cwd), filename);
    }
    
    cout<<(found ? "True" : "False")<<endl;
}