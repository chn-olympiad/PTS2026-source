#include <vector>
#include "starmap.h"

using namespace std;

const int kN = 501;

int e[kN][kN], n, m, k, p;

void init(int c, int t) {
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
  ::n = n, ::m = m, ::k = k, ::p = p;
  fill(e[1], e[n + 1], 0);
  for (int i = 0; i < m; ++i) {
    ++e[u[i]][v[i]];
  }
  if (k % 4 == 2) {
    report(n * (n - 1) / 2);
    if (k == 2) {
      for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
          if (!e[i][j]) {
            invert({i, j});
          }
        }
      }
    }
    return;
  }
  if (k % 4 == 3) {
    vector<vector<int>> op;
    for (int i = 2; i <= n; ++i) {
      for (int j = i + 1; j <= n; ++j) {
        if (!e[i][j]) {
          op.push_back({1, i, j});
          e[1][i] ^= 1, e[1][j] ^= 1, e[i][j] ^= 1;
        }
      }
    }
    int s = n * (n - 1) / 2;
    for (int i = 2, p = 0; i <= n; ++i) {
      if (!e[1][i]) {
        --s;
        if (p) {
          ++s;
          op.push_back({1, p, i});
          e[1][i] ^= 1, e[1][p] ^= 1, e[p][i] ^= 1;
          p = 0;
        } else {
          p = i;
        }
      }
    }
    report(s);
    if (k == 3) {
      for (auto &i : op) {
        invert(i);
      }
    }
    return;
  }
  if (k % 4 == 0) {
    for (int i = 1; i <= n; ++i) {
      for (int j = i + 1; j <= n; ++j) {
        if (!(i == 1 && j == 2) && !e[i][j]) {
          e[i][j] ^= 1, e[1][2] ^= 1;
        }
      }
    }
    report(n * (n - 1) / 2 - !e[1][2]);
    return;
  }
  for (int i = 2; i <= n; ++i) {
    for (int j = i + 1; j <= n; ++j) {
      if (!e[i][j]) {
        e[1][2] ^= 1, e[1][3] ^= 1, e[2][3] ^= 1;
        e[1][i] ^= 1, e[1][j] ^= 1, e[i][j] ^= 1;
      }
    }
  }
  int s = 0, r = 0;
  for (int i = 4; i <= n; ++i) {
    if (!e[1][i]) {
      ++s;
      if (r) {
        --s;
        e[1][2] ^= 1, e[1][3] ^= 1, e[2][3] ^= 1;
        e[1][i] ^= 1, e[1][r] ^= 1, e[r][i] ^= 1;
        r = 0;
      } else {
        r = i;
      }
    }
  }
  if (r) {
    e[1][2] ^= 1, e[2][3] ^= 1, e[3][r] ^= 1, e[1][r] ^= 1;
    r = 0;
  }
  s += !e[1][2] + !e[1][3] + !e[2][3];
  if (e[1][2] + e[1][3] + e[2][3] >= 2) {
    report(n * (n - 1) / 2 - s);
    return;
  }
  if (e[1][3]) {
    for (int i = 4; i <= n; ++i) {
      if (!e[3][i]) {
        s -= 2;
        break;
      }
    }
    report(n * (n - 1) / 2 - s);
    return;
  }
  if (e[1][2]) {
    for (int i = 4; i <= n; ++i) {
      if (!e[2][i]) {
        s -= 2;
        break;
      }
    }
    report(n * (n - 1) / 2 - s);
    return;
  }
  if (e[2][3]) {
    int ds = 0;
    for (int i = 4; i <= n; ++i) {
      if (!e[2][i] && !e[3][i]) {
        ds = max(ds, 4);
      } else if (!e[2][i] || !e[2][i]) {
        ds = max(ds, 2);
      }
    }
    s -= ds;
    report(n * (n - 1) / 2 - s);
    return;
  }
  int ds = 0;
  for (int i = 4; i <= n; ++i) {
    if (!e[2][i] && !e[3][i]) {
      ds = max(ds, 4);
    } else if (!e[2][i] || !e[3][i]) {
      ds = max(ds, 2);
    }
  }
  for (int i = 4; i <= n; ++i) {
    for (int j = i + 1; j <= n; ++j) {
      if (!e[i][j]) {
        ds = max(ds, 2);
      }
    }
  }
  s -= ds;
  report(n * (n - 1) / 2 - s);
  return;
}

/*
C(6,3)=20
C(6,2)=15

1,2,3: 1 1 0 0 0 1 0 0 0 0 0 0 0 0 0
1,2,4: 1 0 1 0 0 0 1 0 0 0 0 0 0 0 0
1,2,5: 1 0 0 1 0 0 0 1 0 0 0 0 0 0 0
1,2,6: 1 0 0 0 1 0 0 0 1 0 0 0 0 0 0
1,3,4: 0 1 1 0 0 0 0 0 0 1 0 0 0 0 0
1,3,5: 0 1 0 1 0 0 0 0 0 0 1 0 0 0 0
1,3,6: 0 1 0 0 1 0 0 0 0 0 0 1 0 0 0
1,4,5: 0 0 1 1 0 0 0 0 0 0 0 0 1 0 0
1,4,6: 0 0 1 0 1 0 0 0 0 0 0 0 0 1 0
1,5,6: 0 0 0 1 1 0 0 0 0 0 0 0 0 0 1

C(6,4)=15

1,2,3,4: 1 1 1 0 0 1 1 0 0 1 0 0 0 0 0
1,2,3,5: 1 1 0 1 0 1 0 1 0 0 1 0 0 0 0
1,2,3,6: 1 1 0 0 1 1 0 0 1 0 0 1 0 0 0
1,2,4,5: 1 0 1 1 0 0 1 1 0 0 0 0 1 0 0
1,2,4,6: 1 0 1 0 1 0 1 0 1 0 0 0 0 1 0
1,2,5,6: 1 0 0 1 1 0 0 1 1 0 0 0 0 0 1
1,3,4,5: 0 1 1 1 0 0 0 0 0 1 1 0 1 0 0
1,3,4,6: 0 1 1 0 1 0 0 0 0 1 0 1 0 1 0
1,3,5,6: 0 1 0 1 1 0 0 0 0 0 1 1 0 0 1
1,4,5,6: 0 0 1 1 1 0 0 0 0 0 0 0 1 1 1


1,2,3,4: 1 1 1 0 0 1 1 0 0 1 0 0 0 0 0
1,2,3,5: 1 1 0 1 0 1 0 1 0 0 1 0 0 0 0
1,2,3,6: 1 1 0 0 1 1 0 0 1 0 0 1 0 0 0
1,2,4,5: 1 0 1 1 0 0 1 1 0 0 0 0 1 0 0
1,2,4,6: 1 0 1 0 1 0 1 0 1 0 0 0 0 1 0
1,2,5,6: 1 0 0 1 1 0 0 1 1 0 0 0 0 0 1
1,3,4,5: 1 1 1 1 0 0 0 0 0 0 0 0 0 0 0
1,3,4,6: 1 1 1 0 1 0 0 0 0 0 0 0 0 0 0
1,3,5,6: 1 1 0 1 1 0 0 0 0 0 0 0 0 0 0
1,4,5,6: 1 0 1 1 1 0 0 0 0 0 0 0 0 0 0
*/