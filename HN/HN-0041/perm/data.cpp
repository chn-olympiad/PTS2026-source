#include <bits/stdc++.h>

using namespace std;

const int MAXN = 3e4 + 10;

mt19937 rd(time(0));
int a[MAXN], n = 8e2;

int main(){
  freopen("perm.in", "w", stdout);
  srand(time(0));
  cout << 0 << ' ' << 1 << '\n';
  cout << n << '\n';
  for(int i = 1; i <= n; i++) a[i] = i - 1;
  random_shuffle(a + 1, a + n + 1);
  for(int i = 1; i <= n; i++) cout << a[i] << ' ';
  return 0;
}