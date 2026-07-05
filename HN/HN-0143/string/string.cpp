#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll kM = 1e5 + 5;
ll c, n, q, k, a[kM], b[kM];
string s;
int main(){
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin >> c >> q;
  while(q--){
    cin >> n >> k >> s;
    s = " " + s;
    if(c <= 3){
      for(int i = 1; i <= n; i++){
        b[i] = s[i] - '0';
      }
      ll m = k;
      for(int k = n; k <= 15; k++){
        ll ans = 0, tmp;
        for(int i = 0; i < (1 << k); i++){
          tmp = 0;
          for(int j = 1; j <= k; j++){
            a[j] = (i >> (j - 1)) & 1;
            if(j + n - 1 > k) continue;
            ll t = 0;
            for(int p = j, tt = 1; tt <= n; tt++, p++){
              t = 0;
              if(a[p] != b[tt]) break;
              t = 1;
            }
            tmp |= t;
          }
          if(!tmp) continue;
          ll ss = 0;
          ans = 0;
          for(int j = 1; j <= k; j++){
            for(int p = j, tmp = 1; p <= k; p++, tmp++){
              if(tmp > n) break;
              if(a[p] == b[tmp] && tmp < n) ans++;
              else if(a[p] < b[tmp]){
                ans += (k - p + 1);
                break;
              }
              else break;
            }
          }
          if(ans == m) break;
        }
        if(ans == m){
          for(int i = 1; i <= k; cout << a[i], i++);
          cout << "\n";
          m = -1;
          break;
        }
      }
      if(m >= 0) cout << "Impossible\n";
      continue;
    } else if(c <= 6){
      for(int i = 1; i <= n; i++){
        a[i] = 0;
      }
      if(n - 1 == 0){
        cout << "Impossible\n";
        continue;
      }
      ll ss = n * (n + 1) / 2 - 1;
      if(k < ss){
        cout << "Impossible\n";
        continue;
      }
      k -= ss;
      ll len = n - 1, cnt = n, kk = k;
      while(k){
        if(k < len){
          a[++cnt] = 1;
          len = 0;
        } else{
          a[++cnt] = 0;
          k -= len;
        }
        if(len < n - 1) len++;
      }
      ll cur = n, tmp = 0;
      len = n - 1, k = kk;
      while(k){
        if(k < len || (k < 2 * len && tmp == 0)){
          b[++cur] = 1;
          len = 0, tmp = 1;
        } else{
          b[++cur] = 0;
          k -= len;
        }
        if(len < n - 1) len++;
      }
      if(cnt < cur){
        for(int i = 1; i <= cnt; i++){
          cout << a[i];
        }
      } else{
        for(int i = 1; i <= cur; i++){
          cout << b[i];
        }
      }
      cout << "\n";
      continue;
    } else{
      cout << "Impossible\n";
    }
  }
  return 0;
}