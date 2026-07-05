#include <fstream>
#include <cstdlib>
#include <algorithm>
#include <numeric>
#include <ctime>
#include <deque>

using namespace std;

int a[300005], n = 1000;

deque<int> q;

int main() {
  srand(time(0));
  while (1) {
ofstream fout("perm.in");
fout << "0 1\n";
  fout << n << '\n';
  q.clear();
  for (int i = 0; i < n; i++) {
    if (rand() % 2) {
      q.push_front(i);
    } else {
      q.push_back(i);
    }
  }
  for (int i : q) {
    fout << i << ' ';
  }
  fout.close();
  system("./perm < perm.in");
  }
  return 0;
}