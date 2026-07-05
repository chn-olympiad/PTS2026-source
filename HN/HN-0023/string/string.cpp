#include<bits/stdc++.h>

using namespace std;

const int MAX = 2e2 + 5, MAXK = 2e3 + 5;

int c, t, n, k;
string s;

namespace WK1{
  string uu, u, ans;
  bool as = 0;
  void chk(){
    bool ok = 0;
    int h = 0;
    for(int l = 0; l < u.size(); l++){
      uu.clear();
      for(int r = l; r < u.size(); r++){
        uu += u[r];
        if(uu == s) ok = 1;
        // cout << uu << ' ' << s << ' ' << l << ' ' << r << ' ' << u << ' ' << u.size() << ' ' << (r < u.size()) << '\n';
        h += (uu < s);  
      }
    }
    if(ok && h == k) ans = u, as = 1;
  }
  void f(int x){
    for(int i = 0; i < u.size(); i++) u[i] = '0';
    for(int i = 0; x;i++, x >>= 1){
      u[i] = ((x & 1) ? '1' : '0');
    }
    chk();
  }
  void wk(int len){
    u += '0';
    for(int i = 0; i < (1 << len); i++){
      f(i);
      if(as){return;};
    }
  }
  void work(){
    cin >> n >> k;
    cin >> s;
    as = 0;
    u.clear(), ans = "Impossible";
    for(int len = 1; len <= 15; len++){
      wk(len);
      if(as){break;};
    }
    cout << ans << '\n';
  }
};

namespace WK2{
  int u;
  int f[MAXK], lst[MAXK];
  const int e = 1e9;
  string ans, uas;
  void work(){
    cin >> n >> k;
    cin >> s;
    ans.clear();
    k -= n * (n - 1) / 2 + n - 1;
    if(k < 0){
      cout << "Impossible\n";
    }else{
      for(int i = 0; i <= k; i++) f[i] = e, lst[i] = 0;
      f[0] = 0;
      for(int i = n - 1; i <= k; i++){
        if(f[i - (n - 1)] + 1 < f[i]){
          f[i] = f[i - (n - 1)] + 1;
          lst[i] = n - 1;
        }
      }
      for(int len = n - 2; len >= 1; len--){
        for(int i = len * (len + 1) / 2; i <= k; i++){
          if(f[i - len * (len + 1) / 2] + len + 1 < f[i]){
            f[i] = f[i - len * (len + 1) / 2] + len + 1;
            lst[i] = len;
          }
        }
      }
      if(f[k] == e){
        cout << "Impossible\n";
      }else{
        for(int i = 1; i <= n; i++) cout << '0';
        int x = k;
        while(x != 0){
          if(lst[x] == n - 1){
            ans += '0';
            x -= n - 1;
          }else{
            for(int i = 1; i <= lst[x]; i++) ans += '0';
            ans += '1';
            x -= lst[x] * (lst[x] + 1) / 2;
          }
        }
        for(int i = (int)ans.size() - 1; i >= 0; i--){
          cout << ans[i];
        }
        cout << '\n';
      }
    }
  }
}

void solve(){
  if(0 <= c && c <= 3){WK1::work();}
  else if(4 <= c && c <= 6){WK2::work();}
  
}

int main(){
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(false), cin.tie(0);
  cin >> c >> t;
  while(t--){
    solve();
  }
  return 0;
}