#ifndef AUTOCOMPLETE_H
#define AUTOCOMPLETE_H
#include <string>
#include <vector>

using namespace std;
vector<string> get_commands();
vector<string> get_files_in_dir(const string& pattern = "");
string autocomplete(const string& input);
void display_autocmp(const string& prefix);
string get_ip_autocmp();
void disb_raw_md();
void enb_raw_md();

#endif