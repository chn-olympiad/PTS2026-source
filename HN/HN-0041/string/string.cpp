#include <bits/stdc++.h>

using namespace std;

const int MAXN = 2e3 + 10;

int T, c, n, k;
string s, t, s1;

bool Check(int n, int m, string t){

  if(int(t.find(s1)) == -1) return 0;

  string t1;
  int cnt = 0;
  for(int l = 1; l <= m; l++){
    t1 = " ";
    for(int r = l; r <= m; r++){
      t1 += t[r];
      cnt += (t1 < s);
      if(cnt > k) break;
    }
    if(cnt > k) break;
  }
  return cnt == k;
}

void Solve(){
  cin >> n >> k >> s1;
  s = ' ' + s1;
  if(1 <= c && c <= 3){
    for(int len = n; len <= 15; len++){
      for(int i = 0; i < (1 << len); i++){
        t = " ";
        for(int j = 0; j < len; j++){
          int x = (i >> j) & 1;
          t += char(x + '0');
        }
        if(Check(n, len, t)){
          for(int i = 1; i <= len; i++){
            cout << t[i];
          }
          cout << '\n';
          return ;
        }
      }
    }
  } else if(4 <= c && c <= 6){
    string ans = "";
    int _k = k;

    if((n + (n - (n - 2))) * (n - 1) / 2 <= k){
      t = "";
      
      for(int i = 1; i <= 2000; i++){
        k = _k, t = "";
        int c = (i < n ? (i + 1) * i / 2 : (i + (i - (n - 2))) * (n - 1) / 2);

        if(c > k) break;
        
        for(int j = 1; j <= i; j++) t += '0';
        k -= c;

        bool f = 1;
        while(k){
          int p = 0;
          for(int i = 1; i <= 2000; i++){
            int cnt = 0;
            if(i < n){
              cnt = (i + 1) * i / 2;
            } else {
              cnt = (i + (i - (n - 2))) * (n - 1) / 2;
            }
            if(cnt > k){
              p = i - 1;
              break;
            }
          }
          if(p == 0) break;

          int cnt = (p < n ? (p + 1) * p / 2 : (p + (p - (n - 2))) * (n - 1) / 2);
          // cout << p << ' ' << cnt  << ' ' << k << '\n';
          t += '1';
          for(int i = 1; i <= p; i++) t += '0';
          k -= cnt;
          if(!k){
            f = 1;
            break;
          }
        }
        
        // cout << c << ' ' << i << ' ' << t.size() << '\n';
        if(f && (ans == "" || t.size() < ans.size())){
          ans = t;
        }
      }

      cout << ans << '\n';
      return ;
    }
  }
  cout << "Impossible\n";
}

int main(){
  ios::sync_with_stdio(0), cin.tie(0);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin >> c >> T;
  while(T--){
    Solve();
  }
  return 0;
}