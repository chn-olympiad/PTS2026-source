#include <bits/stdc++.h>

using namespace std;

int main() {
  system("g++ ac.cpp -o ac -O2");
  system("g++ wa.cpp -o wa -O2");
  system("g++ gen.cpp -o gen -O2");
  for (int i = 1; i <= 2000; i++) {
    cout << "Case #" << i << ": ";
    system("./gen > test.in");
    system("./ac < test.in > ans.out");
    system("./wa < test.in > test.out");
    if (system("diff test.out ans.out -Z")) {
      break;
    }
    cout << "AC\n";
  }
  return 0;
}