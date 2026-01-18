#include "history.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <algorithm>

using namespace std;

const int max_his = 20;
const string HISTORY_FILE = ".shell_history";

vector<string>his_commd;
int hist_ind = -1;


//This function initializes the history by loading commands from the history file into memory.
//It reads up to max_his commands from the file and stores them in the his_commd vector.
void init_his(){
    ifstream history_file(HISTORY_FILE);
    if(history_file.is_open()){
        string line;
        while(getline(history_file, line) && his_commd.size() <max_his){
            if (!line.empty()) his_commd.push_back(line);
        }
        history_file.close();
    }
}


//This function adds a new command to the history.
//It ensures that duplicate consecutive commands are not added and maintains the history size within max_his
void add_his(const string& command) {
    if(command.empty())return;
    if(command== "history")return;
    his_commd.push_back(command);
    
    
    if(his_commd.size() >max_his)his_commd.erase(his_commd.begin());
    ofstream history_file(HISTORY_FILE);
    if (history_file.is_open()){
        for (const auto& c : his_commd){
            history_file << c << endl;
        }
        history_file.close();
    }
    hist_ind = his_commd.size();
}

void his_display(int ct) {
    int st = 0;
    if(ct >0){
        st = max(0, (int)his_commd.size()-ct);
    }
    for (int i = st;i<his_commd.size();i++){
        cout<<his_commd[i]<<endl;
    }
}


//This function retrieves a command from history based on an offset.
//It adjusts the hist_ind index by the given offset and ensures it stays within valid bounds.
//It returns the command at the updated index or an empty string if the history is empty.   
string his_comd_list(int offset){
    if(his_commd.empty()) return "";
    hist_ind += offset;
    
    if(hist_ind < 0){
        hist_ind = 0;
    }
    else if(hist_ind >= (int)his_commd.size()) 
    {
        hist_ind =his_commd.size()-1;
    }
    
    if(hist_ind>= 0 && hist_ind<(int)his_commd.size()){
        return his_commd[hist_ind];
    }
    return "";
}

//This function retrieves the previous command from history based on the current index.
string his_prevcomd_list(int& ind_his){
    if (his_commd.empty()) {
        return "";
    }
    
    if(ind_his == -1){
       ind_his = his_commd.size() - 1;
    } 
    else if(ind_his>0){
        ind_his--;
    }
    return his_commd[ind_his];
}

//This function retrieves the next command from history based on the current index.
string his_upcomd_list(int& ind_his){
    if(his_commd.empty() || ind_his == -1){
        return "";
    }
    if(ind_his < (int)his_commd.size() - 1){
        ind_his++;
        return his_commd[ind_his];
    } 
    else{
        ind_his = -1;
        return "";
    }
}



//This function handles the 'history' command.
//It displays the last 10 commands.
void run_his(const vector<string>& tokens){
    if(tokens.size() == 1){
        his_display(10); 
    }else if(tokens.size() == 2){
        try{
            int count = stoi(tokens[1]);
            his_display(count);
        }catch (...){
            cout<<"invalid number for history"<<endl;
        }
    }
    else{
        cout <<"Too many arguments for history"<<endl;
    }
}