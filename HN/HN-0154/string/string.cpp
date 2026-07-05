#include<bits/stdc++.h>

#define int long long

using namespace std;

int c, T, n, k;
string s, z;

void solve1(){
  for(int i = n; i <= 15; i++){
    for(int j = 0; j < (1 << i); j++){
      int op = 0, f = 0;
      for(int l = 1; l <= i; l++){
        string t;
        for(int r = l; r <= i; r++){
          t += char((j >> (r - 1) & 1) + '0'), op += (t < s), f |= s == t;
        }
      }
      if(op == k && f){
        for(int k = 1; k <= i; k++){
          cout << (j >> (k - 1) & 1);
        }
        cout << '\n';
        return ;
      }
    }
  }
  cout << "Impossible\n";
  return ;
}

void solve2(){
  int op = 0;
  for(int l = 1; l <= s.size(); l++){
    string t;
    for(int r = l; r <= s.size(); r++){
      t += s[r - 1], op += (t < z);
    }
  }
  if(k < op){
    cout << "Impossible\n";
    return ;
  }
  k -= op;
  string mn;
  for(int z = 0; z <= k / (n - 1); z++){
    int op = k - z * (n - 1), sum = z;
    string t;
    for(int i = 1; i <= z; i++){
      t += '0';
    }
    t += s;
    for(int i = n; i >= 1; i--){
      if(i * (i + 1) / 2 <= op){
        int opp = i * (i + 1) / 2;
        for(int j = 1; j <= op / opp; j++){
          t += '1';
          for(int p = 1; p <= i; p++) t += '0';
        }
        op %= opp;
      }
    }
    if(mn == "" || mn.size() > t.size()){
      mn = t;
    }
  }
  cout << mn << '\n';
}

void solve3(){
  if(k < n * (n + 1) / 2 - 1){
    cout << "Impossible\n";
    return ;
  }
  k -= n * (n + 1) / 2 - 1;
  int mn = 1e18;
  for(int i = 0; k >= (i + 1) * i / 2; i++){
    int op = k - (i + 1) * i / 2 - i * n;
    for(int j = 0; ; j++){
      int p = (i + n + i + n + j - 1) * j / 2;
      if(op < p) break;
      if(op == p) mn = min(mn, i + j);
    }
  }
  for(int i = 0; k >= (i + 1) * i / 2; i++){
    int op = k - (i + 1) * i / 2 - i * n;
    for(int j = 0; ; j++){
      int p = (i + n + i + n + j - 1) * j / 2;
      if(p > op){
        break;
      }
      if(op == p && mn == i + j){
        for(int l = 1; l <= i; l++){
          cout << 0;
        }
        cout << s;
        for(int l = 1; l <= j; l++){
          cout << 0;
        }
        cout << '\n';
        return ;
      }
    }
  }
}

void solve(){
  cin >> n >> k >> s;z = s;
  int f1 = 0, f2 = 0;
  for(int i = 0; i < n; i++){
    f1 |= s[i] == '1';
    f2 |= s[i] == '0';
  }
  if(c >= 1 && c <= 3 && n <= 15){
    solve1();
    return ;
  }
  if(!f1){
    solve2();
    return ;
  }
  if(!f2){
    solve3();
    return ;
  }
}

signed main(){
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
  cin >> c >> T;
  while(T--){
    solve();
  }
  return 0;
}
