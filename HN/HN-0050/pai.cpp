#include <cstdlib>
#include <iostream>

using namespace std;

int main() {
  string s;
  int fs, chk, in;
  cin >> s >> fs >> chk >> in;
  string mem = to_string(1024 * 1024), t = to_string(3);
  string pre = "cd " + s + " && " + (fs ? "" : "ulimit -s " + mem + " && ulimit -v " + mem + " && ulimit -t " + t + " && ");
  auto exec = [&](string cmd) { return system((pre + cmd).c_str()); };
  if (in) {
    if (exec("g++ grader.cpp " + s + ".cpp -o " + s + " -std=gnu++14 -O2 -static")) {
      cout << "CE" << endl;
      return 0;
    }
  } else {
    if (exec("g++ " + s + ".cpp -o " + s + " -O2 -std=gnu++14 -Wall -Wextra -Wconversion -Wshadow" + (fs ? " -fsanitize=address,undefined" : ""))) {
      cout << "CE" << endl;
      return 0;
    }
  }
  if (chk && exec("g++ checker.cpp -o chk -O2 -std=gnu++14 -Wall -Wextra -Wconversion -Wshadow")) {
    cout << "CE" << endl;
    return 0;
  }
  if (exec("g++ gen.cpp -o gen -O2 -std=gnu++14 -Wall -Wextra -Wconversion -Wshadow")) {
    cout << "CE" << endl;
    return 0;
  }
  for (; ; ) {
    exec("./gen");
    if (in) {
      if (exec("time ./" + s + " < " + s + ".in > " + s + ".out")) {
        cout << "RE" << endl;
        break;
      }
    } else {
      if (exec("time ./" + s)) {
        cout << "RE" << endl;
        break;
      }
    }
    if (chk ? exec("./chk " + s + ".in " + s + ".out " + s + ".out") : exec("diff -ZB " + s + ".out " + s + ".out")) {
      cout << "WA" << endl;
      break;
    }
    cout << "OK" << endl;
  }
  return 0;
}