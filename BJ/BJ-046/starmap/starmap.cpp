#include "starmap.h"

#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
  return;
}
void starmap(int n, int m, int k, int p, std::vector<int> uu, std::vector<int> vv) {
  if (k == 2) {
    vector<vector<int>> mat(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < m; i++) mat[uu[i]][vv[i]] = mat[vv[i]][uu[i]] = 1;
    report(n * (n - 1) / 2);
    for (int i = 1; i <= n; i++)
      for (int j = i + 1; j <= n; j++)
        if (!mat[i][j]) invert({i, j});
  } else if (k == 3) {
    vector<set<int>> G(n + 1);
    for (int i = 1; i <= n; i++)
      for (int j = i + 1; j <= n; j++) G[i].emplace(j), G[j].emplace(i);
    for (int i = 0; i < m; i++) G[uu[i]].erase(vv[i]), G[vv[i]].erase(uu[i]);
    int ans = m;
    vector<vector<int>> way;
    while (true) {
      int ok = 0;
      for (int i = 1; i <= n; i++) {
        if (G[i].size() >= 2) {
          int x = *G[i].begin();
          G[i].erase(x), G[x].erase(i);
          int y = *G[i].begin();
          G[i].erase(y), G[y].erase(i);
          ans += 2;
          if (G[x].find(y) != G[x].end()) {
            G[x].erase(y), G[y].erase(x);
            ans++;
          } else {
            G[x].emplace(y), G[y].emplace(x);
            ans--;
          }
          way.push_back({i, x, y});
          ok = 1;
          break;
        }
      }
      if (ok) continue;
      break;
    }
    report(ans);
    for (const auto &one : way) invert(one);
  } else if (n <= 18) {
    vector<vector<int>> id(n + 1, vector<int>(n + 1, 0));
    int tot = 0;
    vector<pair<int, int>> alle;

    for (int i = 1; i <= n; i++)
      for (int j = i + 1; j <= n; j++) id[i][j] = id[j][i] = tot++, alle.emplace_back(i, j);
    
    using bits = bitset<153 + 153>;
    bits cur;
    for (int i = 0; i < m; i++) cur.set(id[uu[i]][vv[i]]);

    vector<bits> basis(tot);
    vector<vector<int>> ori(tot);
    for (int j = 0; j < tot; j++) basis[j].reset();

    for (int S = 0; S < (1 << n); S++) {
      if (__builtin_popcount(S) == k) {
        bits op;
        vector<int> con;
        for (int i = 1; i <= n; i++)
          if (S >> (i - 1) & 1) {
            con.emplace_back(i);
            for (int j = i + 1; j <= n; j++)
              if (S >> (j - 1) & 1) op.set(id[i][j]);
          }
        for (int j = 0; j < tot; j++) {
          if (op[j]) {
            if (basis[j][j]) {
              op ^= basis[j];
            } else {
              basis[j] = op, ori[j] = con;
              basis[j].set(tot + j);
              break;
            }
          }
        }
      }
    }
    // cerr << "basis of " << n << "\n" << flush;
    // for (int j = 0; j < tot; j++) {
    //   cerr << basis[j] << "\n";
    // }

    for (int j = 0; j < tot; j++)
      if (!cur[j]) cur ^= basis[j];
    
    // cerr << "after " << cur << "\n" << flush;
    int ans = 0;
    for (int i = 0; i < tot; i++) ans += cur[i];
    report(ans);
    for (int j = 0; j < tot; j++)
      if (cur[tot + j]) invert(ori[j]);
  } else {
    vector<int> deg(n, 0);
    for (int i = 0; i < m; i++) deg[uu[i]]++, deg[vv[i]]++;
    if (k & 1) {
      int best = 0;
      for (int i = 0; i < n; i++) {
        if ((deg[i] ^ (n - 1)) & 1) best += n - 2;
        else best += n - 1;
      }
      best /= 2;
      report(best);
    } else {
      report(n * (n - 1) / 2);
    }
  }
}
