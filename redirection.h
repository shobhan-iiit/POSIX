#ifndef REDIRECTION_H
#define REDIRECTION_H

#include <string>
#include <vector>

using namespace std;

bool par_redir(const vector<string>& tokens,vector<string>& commandTokens,string& input_file,string& output_file,
    bool& append);

bool set_redir(const string& input_file,const string& output_file,bool append);

#endif