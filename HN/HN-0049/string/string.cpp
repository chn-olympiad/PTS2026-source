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

bool checkans(int k, const string& s, const string& t){
  int n = s.size(), m = t.size();
  LL ret = 1;
  auto ckad = [](int& x, int y) -> bool{
    // cout << x << " " << y << "\n";
    x -= y;
    return x < 0;
  };
  bool ooo = 0;
  for(int i = 0; i < m; i++){
    for(int j = 0; j < n && i + j < m; j++){
      if(s[j] != t[i + j]){
        if(t[i + j] < s[j] && ckad(k, m - i - j)) return 0;
        break;
      }
      if(j != n - 1 && ckad(k, 1)) return 0;
      if(j == n - 1) ooo = 1;
    }
  }
  return ooo == 1 && k == 0;
}

namespace Sub1{
int n, k, ooo = 0;
string s, ans;
void dfs(string t){
  if(szsz(t) >= n && checkans(k, s, t)){
    if(ooo == 0 || szsz(t) < szsz(ans)){
      ooo = 1, ans = t;
    }
    return;
  }
  if(szsz(t) > 15) return;
  t.push_back('0');
  dfs(t);
  t.pop_back();
  t.push_back('1');
  dfs(t);
}
void work(){
  cin >> n >> k >> s;
  ooo = 0;
  dfs("");
  if(ooo) cout << ans << "\n";
  else cout << "Impossible\n";
}
}

namespace Sub2{
int n, k;
string s;
int dp[5003], la[5003], _la[5003];
void work(){
  cin >> n >> k >> s;
  for(int i = 0; i <= k; i++) dp[i] = 1e9;
  for(LL l = n; ; l++){
    LL v = l < n ? (l+1)*l/2 : (l-n+1) * (n-1) + 1ll * n * (n - 1) / 2;
    if(v > k) break;
    dp[v] = l+1, la[v] = 0, _la[v] = l;
  }
  for(LL l = 1; ; l++){
    LL v = l < n ? (l+1)*l/2 : (l-n+1) * (n-1) + 1ll * n * (n - 1) / 2;
    if(v > k) break;
    LL _v = v;
    while(v <= k){
      for(int i = _v; i <= k; i++) if(dp[i-_v]+l+1<dp[i]) dp[i] = dp[i-_v]+l+1, la[i] = i - _v, _la[i] = l;
      v += _v;
    }
  }
  if(dp[k] >= 1e9){
    cout << "Impossible\n";
    return;
  }
  string ans;
  int _k = k;
  while(k > 0){
    for(int i = _la[k]; i >= 1; i--) ans.push_back('0');
    k = la[k];
    ans.push_back('1');
  }
  ans.pop_back();
  // if(!checkans(_k, s, ans)){
  //   cout << "***\n";
  //   exit(0);
  // }
  // cout << ans.size() << "\n";
  cout << ans << "\n";
}
}

namespace Sub3{
int n, k;
string s;
array<int, 4> la[303][3003][2][2];
int dp[303][3003][2][2];
void work(){
  cin >> n >> k >> s;
  // 从后往前
  memset(dp, 0, sizeof dp);
  dp[0][0][0][0] = 1; // 末尾加个 0，但无影响
  for(int i = 0; i <= 300; i++){
    for(int j = 0; j <= k; j++){
      for(int o = 0; o <= 1; o++){
        for(int l = 1; l <= 300; l++){ // + x1
          int v = l < n ? (l+1)*l/2 : (l-n+1) * (n-1) + 1ll * n * (n - 1) / 2;
          int no = o | (l >= n);
          if(i > 0){
            v += min(l+1, n) * i;
          }
          if(i + l <= 300 && j + v <= k && dp[i][j][o][0]){
            dp[i+l][j+v][no][1] = 1, la[i+l][j+v][no][1] = {l, 0, v, o ^ no};
          }
        }
        // +0
        if(dp[i][j][o][1]){
          dp[i+1][j][o][0] = 1, la[i+1][j][o][0] = {1, 1, 0, 0};
        }
        if(dp[i][j][o][0]){
          dp[i+1][j+i][o][0] = 1, la[i+1][j+i][o][0] = {1, 0, i, 0};
        }
      }
    }
    for(int j = 0; j <= k; j++){
      for(int o = 0; o <= 1; o++){
        // if(i <= 10 && (dp[i][j][o][0] | dp[i][j][o][1]) > 0) cout << i << " " << j << " " << o << " " << dp[i][j][o][0] << " " << dp[i][j][o][1] << "\n";
      }
    }
    if((k >= i && dp[i][k-i][1][0]) || dp[i][k][1][1]){
      int o = 1, lc;
      int _k = k;
      if(k >= i && dp[i][k-i][1][0]){
        lc = 0, k -= i;
      }else lc = 1;
      string ans;
      while(i > 0){
        array<int, 4> go = la[i][k][o][lc];
        for(int i = 1; i <= go[0]; i++) ans.push_back('0' + lc);
        // cout << lc << " " << go[0] << " " << go[2] << "\n";
        i -= go[0], k -= go[2], o -= go[3], lc = go[1];
      }
      // rev(ans);
      // cout << ans.size() << "\n";
      cout << ans << "\n";
      // if(!checkans(_k, s, ans)) cout << "***\n";
      return;
    }
  }
  cout << "Impossible\n";
}
}

int cid;

void work(){
  if(1 <= cid && cid <= 3) Sub1::work();
  if(4 <= cid && cid <= 6) Sub2::work();
  if(7 <= cid && cid <= 9) Sub3::work();
}
/*
g++ run.cpp -o run -std=c++14 -O2 -g -Wall -Wextra -fsanitize=address,undefined && time ./run < string1.in

> cid, 1<=t<=5, 1<=n<=200, 1<=k<=3000 特殊性质听多, 3s & 2GB

wc zenmehaiyougouzaoti????????????zhenshigouzaoma? 那为啥大阳历给 .ans 啊

是否有单调性？额很难

可行解问题……梳理 check：

- 考虑 s 每个前缀的出现位置，要求 s 后一位是 1。
- 考虑 t 的一个左端点，往后，哦。
- 考虑右端点，KMP！似乎是线性 check
- 每个 0 反转为 1，计算 kmp 匹配数，往后贡献
- 还要考虑长度比不过的。

别忘了第一个限制，分成 t1+s, s+t2

m 可行 k 真的是区间吗？是不是 k 只要没达到 s 的数就直接。但是 k<=3000。t 全 0 似乎就是极大值。

考虑部分分。A 直接暴搜，B 直接 m=n（额好像不对）, C：

- x1，贡献
  - x1 < n ? (x+1)x/2
  - x1 >= n ? (x1-n+1)*(n-1) + (n)*(n-1)/2
- 空0 或 00 贡献 第二个 0 以及后面的个数。
- x1 + 0 贡献：
  - min(n, x+1) * 0 以及后面的个数
- dp？

回来看 B：

- x0 贡献一样。
- 如果添加一点 1，就可以适当拆分。

45pts 已经很好了，尽力吧

*/
int main(){
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  int T = 1;
  cin >> cid >> T;
  while(T--) work();
  return 0;
}