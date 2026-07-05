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
  while(1) {
    if(system("./gen > perm.in && ./test < perm.in")) exit(1);
  }
}