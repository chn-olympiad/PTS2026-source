#include<bits/stdc++.h>
#define fo(i,a,b)  for(int i=(a);i<=(b);i++)
#define of(i,a,b)  for(int i=(a);i>=(b);i--)
using namespace std;
constexpr int N = 300;
int n, k;
string s;

namespace _456 {
constexpr int N = 5005, inf = 1e9;
int g[N], f[N], lst[N];
void main() {
  cin >> n >> k >> s;
  fo(i, 1, 5000)  g[i] = f[i] = lst[i] = 0;
  s = " " + s;
  fo(i, 1, n - 1) g[i] = i * (i - 1) / 2 + i;
  fo(i, n, 5000) {
    g[i] = g[i - 1] + n - 1;
  }
  fo(i, 1, k)  f[i] = inf;
  for(int i = 1; i < n; i++) {
    of(j, k - 1, g[i]) {
      if(f[j - g[i]] + i + 1 < f[j])
        f[j] = f[j - g[i]] + i + 1, lst[j] = i;
    }
  }
  for(int i = n; i <= 5000 && g[i] <= k; i++) {
    of(j, k, g[i]) {
      if(f[j - g[i]] + i + 1 < f[j])
        f[j] = f[j - g[i]] + i + 1, lst[j] = i;
    }
  }
  if(f[k] == inf) cout << "Impossible\n";
  else {
    while(k) {
      fo(i, 1, lst[k])  cout << 0;
      if(k - g[lst[k]] != 0)  cout << 1;
      k -= g[lst[k]];
    }
    cout << "\n";
  }
}
}
namespace _789 {
void main() {

}
}
namespace _123 {
int S[N], done;
inline int cmp(int l, int r) {
  fo(i, 1, min<int>(r - l + 1, n)) {
    int j = l + i - 1;
    if(S[j] != s[i])
      return S[j] < s[i];
  }
  return (r - l + 1) < n;
}
inline int eq(int l, int r) {
  if(n != (r - l + 1))  return 0;
  fo(i, 1, n) {
    int j = l + i - 1;
    if(S[j] != s[i])
      return 0;
  }
  return 1;
}
inline int check(int n) {
  int sum = 0, sat = 0;
  fo(i, 1, n) fo(j, i, n) sum += cmp(i, j), sat |= eq(i, j);
  return sum == k && sat;
}
void dfs(int dep) {
  if(dep == 16 || done)
    return ;
  fo(i, '0', '1') {
    S[dep + 1] = i;
    if(check(dep + 1)) {
      done = 1;
      break;
    }
  }
  if(done) {
    fo(i, 1, dep + 1) cout << char(S[i]);
    cout << "\n";
    return ;
  }
  fo(i, '0', '1') S[dep + 1] = i, dfs(dep + 1);
}
void main() {
  cin >> n >> k >> s;
  s = " " + s, done = 0;
  dfs(0);
  if(done == 0) cout << "Impossible\n";
}
}
int main() {
  freopen("string.in", "r", stdin);
  freopen("string.out","w",stdout);
  ios::sync_with_stdio(0);
  cin.tie(nullptr);
  //colorful days.
  int c, T;
  cin >> c >> T;
  while(T--) {
    if(1 <= c && c <= 3)  _123::main();
    else if(4 <= c && c <= 6) _456::main();
    else if(7 <= c && c <= 9) _789::main();
  }
}
