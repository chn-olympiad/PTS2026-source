#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define LJY main
#define within :
#define For(i, j, k) for(int i = (j); i <= (k); i++)
#define ForDown(i, j, k) for(int i = (j); i >= (k); i--)
typedef long long ll;
const int N = 3e4 + 5;
mt19937 rnd(chrono::system_clock::now().time_since_epoch().count());
signed LJY() {
  printf("0 %d\n", 10);
  For(i, 1, 10) {
    int n = 10; printf("%d\n", n);
    vector<int> a(n); For(i, 0, n - 1) a[i] = i;
    shuffle(a.begin(), a.end(), rnd);
    For(i, 0, n - 1) printf("%d ", a[i]); puts("");
  }
}