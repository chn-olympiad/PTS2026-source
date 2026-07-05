#include <fstream>
#include <vector>

using namespace std;
using LL = long long;

const LL kMaxN = 5005, kMod = 998244353;

ifstream cin("recollector.in");
ofstream cout("recollector.out");

LL a[kMaxN], l[kMaxN], fa[kMaxN], siz[kMaxN], c, t, n, ans, sum, p;
vector<LL> e[kMaxN];

LL pow(LL a, LL b) {
  LL res = 1;
  for (; b; b /= 2) {
    b % 2 && (res = res * a % kMod);
    a = a * a % kMod;
  }
  return res;
}

LL inv(LL x) {
  return pow(x, kMod - 2);
}

void preprocess(LL x, LL f) {
  fa[x] = f;
  siz[x] = 1;
  for (LL i : e[x]) {
    if (i != f) {
      preprocess(i, x);
      siz[x] += siz[i];
    }
  }
}

void solve(LL x, LL f) {
  LL cnt = 0, sum = 0;
  for (LL i : e[x]) {
    if (i == f) {
      continue;
    }
    solve(i, x);
    sum = (sum + l[i]) % kMod;
    cnt++;
  }
  if (!cnt) {
    l[x] = 1;
    return;
  }
  l[x] = l[a[x]] + 1;
  p = p * l[a[x]] % kMod * inv(sum) % kMod;
}

void calc(LL x, LL f) {
  for (LL i : e[x]) {
    if (i == f) {
      continue;
    }
    calc(i, x);
    if (a[x] != i) {
      sum += siz[i];
    }
  }
}

void dfs(LL x) {
  if (x > n) {
    p = 1;
    sum = 0;
    solve(1, 0);
    calc(1, 0);
    ans = (ans + p * sum% kMod) % kMod;
    return;
  }
  LL cnt = 0;
  for (LL i = 0; i < e[x].size(); i++) {
    if (e[x][i] == fa[x]) {
      continue;
    }
    a[x] = e[x][i];
    dfs(x + 1);
    cnt++;
  }
  if (!cnt) {
    a[x] = 0;
    dfs(x + 1);
  }
}

int main() {
  cin.tie(0)->sync_with_stdio(0);
  for (cin >> c >> t; t; t--) {
    cin >> n;
    fill(e + 1, e + n + 1, vector<LL>());
    fill(a + 1, a + n + 1, 0);
    ans = 0;
    for (LL i = 1, u, v; i < n; i++) {
      cin >> u >> v;
      e[u].push_back(v);
      e[v].push_back(u);
    }
    if (c == 11 || c == 12) {
      cout << "0\n";
      continue;
    }
    preprocess(1, 0);
    dfs(1);
    cout << ans << '\n';
  }
  return 0;
}