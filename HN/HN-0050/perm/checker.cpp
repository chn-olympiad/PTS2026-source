#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char* argv[]) {
  if (argc != 4) {
    return 1;
  }
  ifstream fin(argv[1]), fout(argv[2]);
  string s;
  if (!(fout >> s) || s != "Correct.") {
    return 1;
  }
  int n;
  if (!(fout >> n) || n > 100) {
    return 1;
  }
  return 0;
}