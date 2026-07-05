#include "perm.h"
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
using LL = long long;
using DD = double; // long double
using ULL = unsigned long long;
using UI = unsigned int;
using PII = pair<int, int>;
using i128 = __int128_t;

void init(int c, int t) {
  return;
}

const int MAXN = 3e4 + 3;

int a[MAXN], ans[MAXN], vis[MAXN], b[MAXN];
vector<int> perm(int n) {
  for(int i = 0; i < n; i++){
    a[i] = query(0, i);
    vis[i] = 0, ans[i] = -1;
  }
  for(int i = 0; i < n; i++){
    if(a[i] > 0){
      ans[i] = 0;
      vector<PII> vt;
      vt.push_back({0, i});
      vt.push_back({a[i], i});
      // cout << a[i] << "\n";
      for(int j = i + 1; j < n; j++){
        if(a[j] != a[j - 1]){
          ans[j] = a[j - 1];
          vt.push_back({a[j], j});
        }
      }
      int p = i;
      deque<int> vt2;
      for(int j = 1; j < szsz(vt); j++){
        int l = vt[j-1].first + 1, r = vt[j].first - 1;
        for(int h = vt[j-1].second+1; h < vt[j].second; h++) vt2.push_back(h);
        if(l > r){
          continue;
        }
        // cout << l << " " << r << " " << vt[j-1].second << " " << vt[j].second << "\n";
        b[p] = query(p, vt[j].second);
        while(p > 0 && b[p] != vt[j].first){ p--;
          b[p] = query(p, vt[j].second);
          if(b[p] != b[p + 1]) ans[p] = b[p + 1], vis[b[p+1]] = 1; // cout << b[p+1] << " " << p << "*\n";
          else vt2.push_front(p);
        }
        // for(int x : vt2) cout << x << " ";
        // cout << "&\n";
        for(int h = l; h <= r; h++) if(!vis[h]){
          ans[vt2.back()] = h, vt2.pop_back();
        }
      }
      // cout << vt.back().first << "\n";
      break;
    }
  }
  vector<int> ret;
  for(int i = 0; i < n; i++) vis[i] = 0;
  for(int i = 0; i < n; i++) ret.push_back(ans[i]), vis[ans[i]] = i;
  
  // for(int i = 0; i < n; i++) cout << ans[i] << " ";
  // cout << "\n";
  // for(int i = 0; i < n; i++) cout << vis[i] << " ";
  // cout << "\n";
  return ret;
}
/*
1~3:1e2 调用限制。平方枚举。

4~8: 100 内满分，200 内 4pts。

9～20：3e4，多 15 个也行

80pts+一丁点,已对拍,10:20

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static && time ./perm < perm1.in
*/