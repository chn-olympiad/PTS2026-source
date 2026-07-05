#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
  string s;
  int fs, chk;
  string m = to_string(1024 * 1024), t = to_string(3);
  cin >> s >> fs >> chk;
  string pre = "cd " + s + " && " + (fs ? "" : "ulimit -v " + m + " && ulimit -s " + m + " && ulimit -t " + t + " && ");
  auto exec = [&](string cmd) { return system((pre + cmd).c_str()); };
  if (exec("g++ " + s + ".cpp -o " + s + " -O2 -std=gnu++14 -static -Wall -Wextra -Wconversion -Wshadow" + (fs ? " -fsanitize=address,undefined" : ""))) {
    cout << "CE" << endl;
    return 0;
  }
  if (chk) {
    if (exec("g++ checker.cpp -o chk -O2 -std=gnu++14 -static -Wall -Wextra -Wconversion -Wshadow")) {
      cout << "CE" << endl;
      return 0;
    }
  }
  for (string n; cin >> n; ) {
    exec("cp " + s + n + ".in " + s + ".in");
    if (exec("time ./" + s)) {
      cout << "RE" << endl;
      continue;
    }
    if (chk ? exec("./chk " + s + ".in " + s + ".out " + s + n + ".ans") : exec("diff -ZB " + s + n + ".ans " + s + ".out")) {
      cout << "WA" << endl;
      continue;
    }
    cout << "OK" << endl;
  }
  return 0;
}