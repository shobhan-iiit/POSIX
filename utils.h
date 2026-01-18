#ifndef UTILS_H
#define UTILS_H
#include <string>
#include <vector>

using namespace std;

extern string dir_home;
extern string username;
extern string hostname;

string trim(const string& str);
vector<string> token_cmmnd(const string& input);
vector<string> semicol_split(const string& input);
string disp_path();
string getPrompt();
void dist_prom();
bool isBackgroundCommand(vector<string>& tokens);
bool getip_hist(string& input);

#endif