#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char* argv[]) {
  if (argc != 4) {
    return 1;
  }
  ifstream in(argv[1]), out(argv[2]), ans(argv[3]);
  int tid, tt;
  in >> tid >> tt;
  for (tid = 1; tt--; ++tid) {
    int n, k;
    string s;
    in >> n >> k >> s;
    string f, g;
    out >> f, ans >> g;
    if (g == "Impossible" || f == "Impossible") {
      if (!(g == "Impossible" && f == "Impossible")) {
        cout << "WA #" << tid << endl;
        continue;
      }
      cout << "OK #" << tid << endl;
      continue;
    }
    bool hs = 0;
    int ks = 0;
    for (int i = 0; i < f.size(); ++i) {
      for (int j = i; j < f.size(); ++j) {
        hs |= f.substr(i, j - i + 1) == s;
        ks += f.substr(i, j - i + 1) < s;
      }
    }
    if (hs && ks == k) {
      cout << "OK #" << tid << endl;
    } else {
      cout << "WA #" << tid << endl;
    }
  }
  return 0;
}