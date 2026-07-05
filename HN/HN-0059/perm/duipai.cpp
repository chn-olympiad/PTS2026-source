#include <bits/stdc++.h>

using namespace std;

int main() {
  system("g++ gen.cpp -o gen -O2 -std=c++14");
  system("g++ grader.cpp perm.cpp -o perm -std=c++14 -O2");
  for (;;) {
    system("./gen");
    system("./perm");
    if (system("diff -Z perm.out brute.out")) {
      system("pause");
      return 0;
    }
  }
  return 0;
}