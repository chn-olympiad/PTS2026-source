#include<bits/stdc++.h>
using namespace std;
int n,k,c,t,f[2005],lst[2005];
string s,a;
bool check(string &a){
  bool fl = 0;
  for (int i = 0;i <= a.size() - n;i++){
    if (a.substr(i,n) == s){
      fl = 1;
    }
  }
  if (!fl){
    return 0;
  }
  int ans = 0;
  for(int i = 0;i < a.size();i++){
    int j = i;
    for (;(j < a.size()) && (a.substr(i,j - i + 1) < s);j++){}
    ans += j - i;
  }
  return ans == k;
}
void solve(){
  cin >> n >> k >> s;

  if (c <= 3){
    for (int i = n;i <= 15;i++){
      if (i * (i + 1) / 2 < k){
        continue;
      }
      a = "";
      for (int k = 0;k < i;k++){
        a += "0";
      }
      for (int j = 0;j < (1 << i);j++){
        for (int k = 0;k < i;k++){
          a[k] = ((j >> k) & 1)?'1':'0';
        }
        if (check(a)){
          cout << a << "\n";
          return;
        }
      }
    }
    cout << "Impossible\n";
    return;
  }
  if (c <= 6){
    if (k < n * (n + 1) / 2 - 1){
      cout << "Impossible\n";
      return;
    }
    f[0] = 0;
    auto check = [&](int x){
      return (x < n)?x * (x + 1) / 2:(n - 1) * (x - n) + n * (n + 1) / 2 - 1;
    };
    for (int j = 1;j <= k;j++){
      f[j] = 1e9;
      for (int l = (j == k)?n:1;check(l) <= j;l++){
        if (f[j - check(l)] + l + 1 < f[j]){
          lst[j] = l;
          f[j] = f[j - check(l)] + l + 1; 
        }
      }
    }
    
    string ou = "";
    for (;k;k -= check(lst[k])){
      for (int i = 1;i <= lst[k];i++){
        ou += "0";
      }
      ou += "1";
    }
    cout << ou.substr(0,ou.size() - 1) << "\n"; 
  }
}
signed main(){
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  for (cin >> c >> t;t--;){
    solve();
  }
}
/*
a b c 
c a^b
*/