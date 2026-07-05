#include <bits/stdc++.h>

using namespace std;

int main() {
  string name = "t";
  string cmd = "g++ " + name + ".cpp -o " + name + " -O2 -std=c++14 -Wall -Wshadow -Wextra";
  cout << cmd << '\n';
  //system(cmd.c_str());
  for (string id; cin >> id; ) {
    string in = name + id + ".in";
    string out = name + ".out";
    string ans = name + ".out";
    string cmd = "./" + name + " < " + in + " > " + out;
    cout << cmd << '\n';
    //system(cmd.c_str());
     cmd = "diff " + out + " " + ans + " -Z";
    cout << cmd << '\n';
    //system(cmd.c_str());
  }
  return 0;
}