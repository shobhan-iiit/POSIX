#ifndef BUILTINS_H
#define BUILTINS_H
#include <vector>
#include <string>
using namespace std;

extern string dir_prev;

void run_pwd();
void run_echo(const vector<string>& tokens);
void run_cd(const vector<string>& tokens);
void run_ls(const vector<string>& tokens);
void run_pinfo(const vector<string>& tokens);
void run_sea(const vector<string>& tokens);
void run_his(const vector<string>& tokens);

#endif