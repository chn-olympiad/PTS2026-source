#include <fstream>
#include <vector>

using namespace std;

const int kMaxN = 1005;

ifstream cin("night.in");
ofstream cout("night.out");

int a[kMaxN], b[kMaxN], c, t, n, m, hasAns;
vector<int> v, ans;

bool check(int l, int r) {
  for (int i = 1; i <= m; i++){
    if (a[l + i - 1] != b[i]) {
      return 0;
    }
  }
  return 1;
}

void dfs(int l, int r) {
  if (hasAns) {
    return;
  }
  if (r - l + 1 == m) {
    if (check(l, r)) {
      hasAns = 1;
      ans = v;
    }
    return;
  }
  int x = a[l], y = a[l + 1];
  a[r + 1] = x ^ y;
  v.push_back(1);
  dfs(l + 2, r + 1);
  v.pop_back();
  a[l] = x, a[l + 1] = y;

  x = a[r], y = a[r - 1];
  a[l - 1] = x ^ y;
  v.push_back(2);
  dfs(l - 1, r - 2);
  v.pop_back();
  a[r] = x, a[r - 1] = y;
}

int main() {
  cin.tie(0)->sync_with_stdio(0);
  for (cin >> c >> t; t; t--) {
    cin >> n >> m;
    int sum = 0;
    for (int i = 1; i <= n; i++) {
      cin >> a[i + n];
      sum ^= a[i + n];
    }
    for (int i = 1; i <= m; i++) {
      cin >> b[i];
    }
    if (m == 1) {
      if (sum == b[1]) {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) {
          cout << 1 << " \n"[i == n - m];
        }
      } else {
        cout << "No\n";
      }
      continue;
    }
    hasAns = 0;
    dfs(n + 1, 2 * n);
    if (!hasAns) {
      cout << "No\n";
      continue;
    }
    cout << "Yes\n";
    if (ans.empty()) {
      cout << '\n';
    }
    for (int i = 0; i < ans.size(); i++) {
      cout << ans[i] << " \n"[i == ans.size() - 1];
    }
  }
  return 0;
}