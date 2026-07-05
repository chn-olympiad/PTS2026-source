#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char* argv[]) {
  if (argc != 4) {
    return 1;
  }
  ifstream fin(argv[1]), fout(argv[2]), fans(argv[3]);
  int tid, tt;
  fin >> tid >> tt;
  for (; tt--; ) {
    int x, f;
    int xs, fs;
    fout >> x >> f;
    fans >> xs >> fs;
    if (x != xs) {
      cout << "Should be " << xs << ", output " << x << endl;
      return 1;
    }
  }
  return 0;
}