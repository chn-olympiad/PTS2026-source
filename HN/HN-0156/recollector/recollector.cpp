#include <bits/stdc++.h>
#define int long long
using namespace std;

const int kMod = 998244353;

int c, t, n, u, v, ans, f[5050][5050], g[5050][5050], sb[5050], tmp[5050], inv[5050];
vector<int> to[5050], ch[5050];

int qpow(int a, int b = kMod - 2) {
  int res = 1;
  for(; b; b >>= 1) {
    if(b & 1) res = res * a % kMod;
    a = a * a % kMod;
  }
  return res;
}

void DFS1(int x, int pa) {
  for(auto i : to[x]) {
    if(i != pa) {
      ch[x].push_back(i);
      DFS1(i, x);
    }
  }
}

void DFS2(int x) {
  //*
  sb[x] = 1;
  g[x][0] = 1;
  for(int _ = 0; _ < ch[x].size(); _++) {
    int i = ch[x][_];
    DFS2(i);
  }
  //cout << x << '\n';

  vector<vector<int> > pr;
  for(int _ = 0; _ < ch[x].size(); _++) {
    int i = ch[x][_];
    for(int j = 1; j <= sb[i]; j++) {
      for(int k = 0; k <= sb[x]; k++) {
        tmp[j + k] = (tmp[j + k] + g[x][k] * f[i][j]) % kMod;
      }
    }
    sb[x] += sb[i];
    vector<int> rr;
    for(int j = 0; j <= sb[x]; j++) {
      g[x][j] = tmp[j];
      rr.push_back(tmp[j]);
      tmp[j] = 0;
    }
    pr.push_back(rr);
  }
  for(int i = 0; i <= sb[x]; i++) g[x][i] = 0;
  g[x][0] = 1;
  sb[x] = 1;

  vector<vector<int> > sr;
  for(int _ = ch[x].size() - 1; _ >= 0; _--) {
    int i = ch[x][_];
    for(int j = 1; j <= sb[i]; j++) {
      for(int k = 0; k <= sb[x]; k++) {
        tmp[j + k] = (tmp[j + k] + g[x][k] * f[i][j]) % kMod;
      }
    }
    sb[x] += sb[i];
    vector<int> rr;
    for(int j = 0; j <= sb[x]; j++) {
      g[x][j] = tmp[j];
      rr.push_back(tmp[j]);
      tmp[j] = 0;
    }
    sr.push_back(rr);
  }
  reverse(sr.begin(), sr.end());
  if(g[x][0]) {
    f[x][1] = 1;
  }else if(ch[x].size() == 1) {
    for(int i = 0; i <= sb[x]; i++) f[x][i + 1] = g[x][i];
  }else {
    //cout << x << ' ' << ch[x].size() << '\n';
    for(int _ = 0; _ < ch[x].size(); _++) {
      int i = ch[x][_];
      int ss = sb[x] - sb[i];
      if(!_) {
        for(int __ = 0; __ < sr[_ + 1].size(); __++) tmp[__] = sr[_ + 1][__];
      }else if(_ == ch[x].size() - 1) {
        for(int __ = 0; __ < pr[_ - 1].size(); __++) tmp[__] = pr[_ - 1][__];
      }else {
        for(int __a = 0; __a < pr[_ - 1].size(); __a++) {
          for(int __b = 0; __b < sr[_ + 1].size(); __b++) {
            tmp[__a + __b] = (tmp[__a + __b] + pr[_ - 1][__a] * sr[_ + 1][__b]) % kMod;
          }
        }
      }
      //cout << x << ' ' << i << '\n';
      for(int __a = 0; __a <= ss; __a++) {
        for(int __b = 0; __b <= sb[i]; __b++) {
          f[x][__b + 1] = (f[x][__b + 1] + tmp[__a] * f[i][__b] % kMod * __b % kMod * inv[__a + __b]) % kMod;
          ans = (ans + tmp[__a] * f[i][__b] % kMod * __a % kMod * inv[__a + __b] % kMod * sb[i]) % kMod; // tuihuo!
        }
      }
      for(int __ = 0; __ <= ss; __++) tmp[__] = 0;
    }
  }
  //cout << x << '\n';
  //for(int i = 0; i <= sb[x]; i++) cout << f[x][i] << ' ';
  //cout << '\n';
  //for(int i = 0; i <= sb[x]; i++) cout << g[x][i] << ' ';
  //cout << '\n';
  //cout << "-------------------\n";
  //*/
}

signed main() {
  freopen("recollector.in", "r", stdin);
  freopen("recollector.out", "w", stdout);
  for(int i = 1; i <= 5030; i++) inv[i] = qpow(i);
  for(cin >> c >> t; t--; ) {
    cin >> n;
    for(int i = 1; i < n; i++) {
      cin >> u >> v;
      to[u].push_back(v), to[v].push_back(u);
    }
    DFS1(1, 0);
    /*
    for(int i = 1; i <= n; i++) {
      cout << i << ": ";
      for(auto j : ch[i]) cout << j << ' ';
      cout << '\n';
    }
    //*/
    DFS2(1);
    cout << ans << '\n';

    ans = tmp[0] = 0;
    for(int i = 1; i <= n; i++) {
      for(int j = 0; j <= n; j++) f[i][j] = g[i][j] = 0;
      sb[i] = tmp[i] = 0;
      to[i].clear(), ch[i].clear();
    }
  }
  return 0;
}
