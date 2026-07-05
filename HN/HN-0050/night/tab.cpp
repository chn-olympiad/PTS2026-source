#include <algorithm>
#include <vector>

using namespace std;
using ll = long long;
using pii = pair<int, int>;

#ifdef LOCAL_IO
#include <iostream>
#else
#include <fstream>
const string FILENAME = "night";
ifstream cin(FILENAME + ".in");
ofstream cout(FILENAME + ".out");
#endif

const int kN = 101;

bool f[kN + 5][kN + 5];

int main() {
  cin.tie(0)->sync_with_stdio(0);
  f[1][0] = f[0][1] = 1;
  for (int i = 2; i <= kN - 1 + kN - 1; ++i) {
    for (int j = 0; j < kN; ++j) {
      int k = i - j;
      if (0 <= k && k < kN) {
        f[j][k] = (j >= 2 && f[j - 2][k + 1]) || (k >= 2 && f[j + 1][k - 2]);
      }
    }
  }
  for (int i = 0; i <= 30; ++i) {
    for (int j = 0; j <= 30; ++j) {
      cout << (f[i][j] ? ' ' : 'x');
    }
    cout << '\n';
  }
  return 0;
}