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
using ULL = unsigned long long;
using UI = unsigned int;
using PII = pair<int, int>;
using DD = double; // long double
using i128 = __int128_t;

int n, m;
int a[253], b[253];
vector<int> ans;
deque<int> s;
int ooo = 0;

void dfs(){
  if(ooo) return;
  if(s.size() == m){
    bool ck = 0;
    for(int i = 1; i <= m; i++) if(s[i-1] != b[i]) ck = 1;
    if(ck == 0){
      ooo = 1;
      cout << "Yes\n";
      for(int x : ans) cout << x << " ";
      cout << "\n";
    }
    return;
  }
  int x, y;
  x = s.back(), s.pop_back();
  y = s.back(), s.pop_back();
  s.push_front(x ^ y);
  ans.push_back(2), dfs(), ans.pop_back();
  s.pop_front();
  s.push_back(y), s.push_back(x);
  
  x = s.front(), s.pop_front();
  y = s.front(), s.pop_front();
  s.push_back(x ^ y);
  ans.push_back(1), dfs(), ans.pop_back();
  s.pop_back();
  s.push_front(y), s.push_front(x);
}

void work(){
  cin >> n >> m;
  if(m == 1){
    int y = 0;
    for(int i = 1, x; i <= n; i++) cin >> x, y ^= x;
    int z;
    cin >> z;
    if(y != z){
      cout << "No\n";
      return;
    }
    cout << "Yes\n";
    for(int i = 1; i <= n - m; i++) cout << 1 << " ";
    cout << "\n";
    return;
  }
  ooo = 0;
  int z = 0;
  for(int i = 1; i <= n; i++) cin >> a[i], z ^= a[i];
  for(int i = 1; i <= m; i++) cin >> b[i], z ^= b[i];
  if(z != 0){
    cout << "No\n";
    return;
  }
  s.clear(), ans.clear();
  for(int i = 1; i <= n; i++) s.push_back(a[i]);
  dfs();
  if(ooo) return;
  // for(int i = 0; i <= n && i + m-2 <= n; i++){
  //   bool ooo = 0;
  //   for(int j = 2; j < m; j++){
  //     if(a[i + j - 1] != b[j]) ooo = 1;
  //   }
  //   if(ooo == 1) continue;
  //   ans.clear(), s1.clear(), s2.clear();
  //   for(int j = i; j > 0; j--) s1.push_back(a[j]);
  //   for(int j = i+m-1; j <= n; j++) s2.push_back(a[j]);
  //   if(s1.size() + s2.size() <= 16){
  //     int z = 0;
  //     for(int x : s1) z ^= x;
  //     for(int x : s2) z ^= x;
  //     if(z != (b[1] ^ b[m])) continue;
  //     if((szsz(s1) + szsz(s2)) % 2 == 1) continue;
  //     for(int x : s1) cout << x << " ";
  //     cout << "\n";
  //     for(int x : s2) cout << x << " ";
  //     cout << "\n";
  //     dfs();
  //     cout << b[1] << " " << b[m] << "***\n";
  //     if(ooo) return;
  //     continue;
  //   }
  // }
  cout << "No\n";
}
/*
g++ night.cpp -o night -std=c++14 -O2 -g -Wall -Wextra -fsanitize=address,undefined && time ./night < night2.in > test.out
12:44 了 wwwwwww

> 1<=t<=1e3, 1<=m<=n<=250, 0<=v<2^30

wc 又是构造。判断 Yes No 有 50% 分

yihuo当然移项了。

m<=2 简单？
*/
int main(){
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  int T = 1, cid;
  cin >> cid >> T;
  while(T--) work();
  return 0;
}