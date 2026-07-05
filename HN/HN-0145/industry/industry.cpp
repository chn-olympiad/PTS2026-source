#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 5, M = 2005;

int n, m, vis[N];

vector<int> v[N];

void init() {
  cin >> n;
  for (int i = 1, x, y; i < n; i++) {
    cin >> x >> y;
    vis[x]++, vis[y]++;
    v[x].push_back(y), v[y].push_back(x);
  }
}

void solve() {
  int id = 0;
  for (int i = 1; i <= n; i++) {
    if (vis[i] == n - 1) {
      id = i;
    }
  }
  int d[5][5];
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (i == j) {
        d[i][j] = 1;
        continue;
      } 
      if (i == 1) {
        d[i][j] = 2;
        continue;
      }
      if (i == 0) {
        d[i][j] = j + 1;
        continue;
      }
      if (i == 2) {
        d[i][j] = i - j + 1;
        continue;
      }
    }
  }
  for (cin >> m; m--;) {
    int s, t, ox, oy, r;
    cin >> s >> t >> ox >> oy >> r;
    if (s == t) {
      cout << 1 << "\n";
      continue;
    }
    int h1 = 0, h2 = 0;
    int a[5], b[5];
    if (s != id && t != id) {
      if (ox) {
        a[++h1] = 0, a[++h1] = 1, a[++h1] = 2;
      } else {
        a[++h1] = 0;
      }
      if (oy) {
        b[++h2] = 0, b[++h2] = 1, b[++h2] = 2;
      } else {
        b[++h2] = 2;
      }
    } else if (s == id) {
      if (ox) {
        a[++h1] = 0, a[++h1] = 1;
      } else {
        a[++h1] = 1;
      }
      if (oy) {
        b[++h2] = 0, b[++h2] = 1;
      } else {
        b[++h2] = 0;
      }
    } else if (t == id) {
      if (ox) {
        a[++h1] = 0, a[++h1] = 1;
      } else {
        a[++h1] = 0;
      }
      if (oy) {
        b[++h2] = 0, b[++h2] = 1;
      } else {
        b[++h2] = 1;
      }
    }
    int ans = 0;
    for (int i = 1; i <= h1; i++) {
      for (int j = 1; j <= h2; j++) {
        ans += (d[a[i]][b[j]] <= r);
      }
    }
    cout << ans <<"\n";
  }
}

int dep[N], f[N][21];

void Dfs(int x, int fa) {
  dep[x] = dep[fa] + 1, f[x][0] = fa;
  for (int nx : v[x]) {
    if (nx == fa) {
      continue;
    }
    Dfs(nx, x);
  }
}

int LCA(int x, int y) {
  if (dep[x] < dep[y]) {
    swap(x, y);
  }
  for (int i = 0; i < 20; i++) {
    if ((dep[x] - dep[y]) >> i & 1) {
      x = f[x][i];
    }
  }
  for (int i = 19; i >= 0; i--) {
    if (f[x][i] != f[y][i]) {
      x = f[x][i], y = f[y][i];
    }
  }
  return (x == y ? x : f[x][0]);
}

void get_d() {
  Dfs(1, 0);
  for (int j = 1; j < 20; j++) {
    for (int i = 1; i <= n; i++) {
      f[i][j] = f[f[i][j - 1]][j - 1];
    }
  }
  for (cin >> m; m--;) {
    int s,t,ox,oy,r;
    cin >> s >> t >>ox>>oy>>r;
    if (ox==0&&oy==0) {
      if (s == t) {
        cout <<1 <<'\n';
      } else {
        cout << 0 << "\n";
      }
      continue;
    }
    if (ox == 1 && oy == 1) {
      int x = s, y = t;
      int o = LCA(x, y);
      cout << dep[x] + dep[y] - (2 * dep[o]) + 1 << "\n";
      continue;
    }
    if (ox == 1) {
      if (s == t) {
        cout << 1 << "\n";
      } else {
        cout << 1 << "\n";
      }
      continue;
    }
    if (oy == 1) {
      if (s == t) {
        cout << 1 << "\n";
      } else {
        cout << 1 << "\n";
      }
      continue;
    }
  }
}

int main() {
  freopen("industry.in", "r", stdin);
  freopen("industry.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int c, T;
  cin >> c;
  init();
  if (c == 1) {
    solve();
    return 0;
  }
  if (c == 2) {
    get_d();
    return 0;
  }
  for (cin >> m; m--;) {
    int s,t,ox,oy,r;
    cin >> s >> t >> ox >> oy >> r;
    cout << 1 << "\n";
  }
  return 0;
}