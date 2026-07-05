#include <bits/stdc++.h>

using namespace std;

int main() {
  system("g++ data.cpp -o data -std=c++14 -O2");
  system("g++ brute.cpp -o brute -std=c++14 -O2");
  system("g++ sol.cpp -o sol -std=c++14 -O2");
  for (;;) {
    system("./data");
    system("./brute");
    system("./sol");
    if (system("diff -Z brute.out sol.out") {
      system("pause");
      return 0;
    }
  }
  return 0;
}