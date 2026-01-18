#ifndef HISTORY_H
#define HISTORY_H

#include <string>
#include <vector>

using namespace std;

void init_his();
void add_his(const string& command);
void run_his(const vector<string>& tokens);
void his_display(int count = -1);
string his_comd_list(int offset);
string his_prevcomd_list(int& ind_his);
string his_upcomd_list(int& ind_his);

#endif