#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
#define ALL(x) (x).begin(),(x).end()
#define rALL(x) (x).rbegin(),(x).rend()
#define srt(x) sort(ALL(x))
#define rsrt(x) sort(rALL(x))
#define rev(x) reverse(ALL(x))
#define szsz(x) (int)(x.size())
#define lb(v,x) (int)(lower_bound(ALL(v),x)-v.begin())
#define ub(v,x) (int)(upper_bound(ALL(v),x)-v.begin())
#define uni(v) v.resize(unique(ALL(v))-v.begin())
#define popc(x) __builtin_popcount(x)
using LL = long long;
using DD = double; // long double
using ULL = unsigned long long;
using UI = unsigned int;
using PII = pair<int, int>;
using i128 = __int128_t;

void init(int c, int t) {
  return;
}

namespace Sub1{
int n, a[503][503];
void work(){
  for(int i = 1; i < n; i++){
    for(int j = i + 1; j < n; j++){
      if(!a[i][j]) a[i][n] ^= 1, a[j][n] ^= 1;
    }
  }
  int ans = n * (n - 1) / 2 - (n-1), cnt = 0;
  vector<int> vt;
  for(int i = 1; i < n; i++) ans += a[i][n] == 1;
  for(int i = 1; i < n; i++) if(a[i][n] == 0) cnt += 1, vt.push_back(i);
  ans += cnt / 2;
  report(ans);
  for(int i = 1; i < n; i++){
    for(int j = i + 1; j < n; j++){
      if(!a[i][j]) invert(vector<int>{i, j, n});
    }
  }
  while(szsz(vt) >= 2){
    int x = vt.back(); vt.pop_back();
    int y = vt.back(); vt.pop_back();
    // cout << x << " " << y << "\n";
    invert(vector<int>{y, x, n});
  }
}
}

namespace Sub2{
int n, k, a[503][503], b[503], c[503];
vector<vector<int>> go, ans, tmp;
void dfs1(int x, vector<int> vt){
  if(x == n + 1){
    if(vt.size() == k) go.push_back(vt);
    return;
  }
  dfs1(x + 1, vt);
  vt.push_back(x);
  dfs1(x + 1, vt);
}
map<int, int> mp;
int _ans = 0;
void dfs(int s){
  if(popc(s) > _ans){
    ans = tmp, _ans = popc(s); 
  }
  if(mp.find(s) != mp.end()) return;
  mp[s] = 0;
  for(vector<int> g : go){
    for(int x : g){
      for(int y : g){
        if(x < y){
          // cerr << ((n-x)*(n-x-1)/2+n-y+1 - 1) << "\n";
          s ^= (1 << ((n-x)*(n-x-1)/2+n-y+1 - 1)), tmp.push_back(g);
          dfs(s);
          s ^= (1 << ((n-x)*(n-x-1)/2+n-y+1 - 1)), tmp.pop_back();
        }
      }
    }
  }
}
void work(){
  if(k == 2){
    report(n * (n - 1) / 2);
    for(int i = 1; i <= n; i++){
      for(int j = i + 1; j <= n; j++){
        if(!a[i][j]) invert(vector<int>{i, j});
      }
    }
    return;
  }
  int s = 0;
  for(int i = 1; i <= n; i++){
    for(int j = i + 1; j <= n; j++) s = s * 2 + a[i][j];
  }
  _ans = 0, tmp.clear(), ans.clear(), mp.clear();
  go.clear();
  // cout << popc(s) << "\n";
  dfs1(1, vector<int>{});
  dfs(s);
  report(_ans);
  for(vector<int> g : ans){
    invert(g);
  }
}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  if(k == 3){
    Sub1::n = n;
    for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) Sub1::a[i][j] = 0;
    for(int i = 0; i < m; i++) Sub1::a[u[i]][v[i]] ^= 1;
    Sub1::work();
    return;
  }
  Sub2::n = n, Sub2::k = k;
  for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) Sub2::a[i][j] = 0;
  for(int i = 0; i < m; i++) Sub2::a[u[i]][v[i]] ^= 1;
  Sub2::work();
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static && time ./starmap < starmap4.in > test.out

1<=t<=10, 4<=n<=500, 2<=k<=n-2, n(n-1)/2 <=p<=2e5, sn<=3000（不知道和 5000 有啥差别）1.5s & 1GB

输出最值有 25%，不过看上去不太重要。第二个数表示方案是否正确。

从可行解入手，naive 的想法是从小到大处理，但是 k>2 就难办了。考虑 k=3(2.in & 4.in)，先全留给后面，再做。

是不是都能全留给后面，再做。试过了，不行。

暴力，呃啊，跳了
*/