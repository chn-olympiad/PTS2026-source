#include "starmap.h"
#include <bits/stdc++.h>
#define ppc __builtin_popcountll
using namespace std;
using ull = unsigned long long;
using pii = pair<int, int> ;

mt19937_64 gen(random_device{} ());
int rnd(int l, int r) {
  return uniform_int_distribution<> (l, r) (gen);
}

const int kN = 505, kE = 5005;
int cid;
bool e[kN][kN], f[kN][kN];
int tc;

void init(int c, int t) { cid = c; }

namespace SubTask1 {

const int kN = 105, kE = 305;
int c, cc;
int ans_m, ans_f;
int id[kN][kN];
ull w[kE], from[kE], tmp[kE];
pii edge[kE];

void Insert(ull b) {
  auto tb = b;
  ull fr = (1ull << cc);
  for(int i = c - 1; ~i; i--) {
    if(!((b >> i) & 1)) continue;
    if(!w[i]) {
      w[i] = b;
      from[i] = fr;
      tmp[cc++] = tb;
      return ;
    } else {
      b ^= w[i];
      fr ^= from[i];
    }
  }
}

void DFS(int x, ull msk, int fr) {
  if(ppc(msk | ((1ull << x + 1) - 1)) <= ppc(ans_m)) return ;
  if(x < 0) {
    ans_m = msk;
    ans_f = fr;
    return ;
  }
  if(!w[x]) return DFS(x - 1, msk, fr);
  DFS(x - 1, msk, fr);
  DFS(x - 1, msk ^ w[x], fr ^ from[x]);
}

void Solve(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  c = cc = 0;
  for(int i = 1; i <= n; i++) {
    for(int j = i + 1; j <= n; j++) {
      edge[c] = pii {i, j};
      id[i][j] = id[j][i] = c++;
    }
  }
  memset(w, 0, sizeof(w));
  memset(from, 0, sizeof(from));
  memset(tmp, 0, sizeof(tmp));
  for(int s = 2; s < (1 << n + 1); s += 2) {
    if(ppc(s) != k) continue;
    ull tmp = 0;
    for(int i = 1; i <= n; i++) {
      if(!((s >> i) & 1)) continue;
      for(int j = i + 1; j <= n; j++) {
        if((s >> j) & 1) tmp |= (1ull << id[i][j]);
      }
    }
    Insert(tmp);
  }
  for(int i = 0; i < c; i++) {
    for(int j = i - 1; ~j; j--) {
      if((w[i] >> j) & 1) {
        w[i] ^= w[j];
        from[i] ^= from[j];
      }
    }
  }
  ull bg = 0;
  for(int i = 0; i < m; i++) bg |= (1ull << id[u[i]][v[i]]);
  ans_m = ans_f = 0;
  DFS(c - 1, bg, 0);
  report(ppc(ans_m));
  for(int i = 0; i < cc; i++) {
    if((ans_f >> i) & 1) {
      set<int> st;
      for(int j = 0; j < c; j++) {
        if((tmp[i] >> j) & 1) {
          st.insert(edge[j].first);
          st.insert(edge[j].second);
        }
      }
      invert(vector<int> (st.begin(), st.end()));
    }
  }
}

}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  if((cid == 1) || (cid == 2)) {
    return SubTask1::Solve(n, m, k, p, u, v);
  }
  tc++;
  memset(e, 0, sizeof(e));
  memset(f, 0, sizeof(f));
  auto Flip = [&](int u, int v) { e[u][v] ^= 1, e[v][u] ^= 1; };
  for(int i = 0; i < m; i++) {
    f[u[i]][v[i]] ^= 1;
    f[v[i]][u[i]] ^= 1;
    Flip(u[i], v[i]);
  }
  bool qwq = 0;
  vector<vector<int>> opr;
  for(int u = 1; u <= n; u++) {
    for(int v = u + 1; v < n; v++) {
      if(f[u][v]) continue;
      if(k % 4 == 0) {
        Flip(u, v);
        Flip(n, n - 1);
      } else if(k % 4 == 1) {
        qwq ^= 1;
        Flip(u, v);
        Flip(n, u);
        Flip(n, v);
      } else if(k % 4 == 2) {
        Flip(u, v);
      } else {
        Flip(u, v);
        Flip(n, u);
        Flip(n, v);
        if(k == 3) {
          opr.push_back(vector<int> {u, v, n});
        }
      }
    }
  }
  int dlt = 0;
  if(k % 4 == 0) {
    for(int i = 1; i < n; i++) {
      if(!e[n][i]) {
        Flip(n, i);
        Flip(n, n - 1);
      }
    }
  } else if(k % 4 == 1) {
    vector<int> pos;
    for(int i = 1; i < n; i++) {
      if(!e[n][i]) pos.push_back(i);
    }
    for(int i = 0; i + 1 < pos.size(); i += 2) {
      int u = pos[i];
      int v = pos[i + 1];
      Flip(u, v);
      Flip(n, u);
      Flip(n, v);
      qwq ^= 1;
    }
    int mx = -100;
    for(int i = 1; i <= n; i++) {
      int c0 = 0;
      for(int j = 1; j <= n; j++) {
        c0 += ((i != j) && !e[i][j]);
      }
      mx = max(mx, 2 * min(c0, 2) - 3);
    }
    if(qwq) dlt = mx;
  } else if(k % 4 == 2) {
    for(int i = 1; i < n; i++) {
      if(!e[n][i]) Flip(n, i);
    }
  } else if(k % 4 == 3) {
    vector<int> pos;
    for(int i = 1; i < n; i++) {
      if(!e[n][i]) pos.push_back(i);
    }
    for(int i = 0; i + 1 < pos.size(); i += 2) {
      int u = pos[i];
      int v = pos[i + 1];
      Flip(u, v);
      Flip(n, u);
      Flip(n, v);
      if(k == 3) {
        opr.push_back(vector<int> {u, v, n});
      }
    }
  }
  int cnt = dlt;
  for(int i = 1; i <= n; i++) {
    for(int j = i + 1; j <= n; j++) {
      cnt += e[i][j];
    }
  }
  report(cnt);
  if(k == 3) {
    for(auto t : opr) invert(t);
  }
}
