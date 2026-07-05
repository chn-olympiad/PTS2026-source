#include <bits/stdc++.h>

using namespace std;

int main() {
  int op; cin >> op;
  if (op) system("g++ gen.cpp -o gen && ./gen > perm.in");
  system("g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -Wall -Wextra -Wshadow");
  system("time ./perm < perm.in");
  return 0;
}