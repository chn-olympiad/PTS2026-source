#include <bits/stdc++.h>
#define F(i, a, b) for (int i = (a); i <= (b); ++i)
#define dF(i, a, b) for (int i = (a); i >= (b); --i)
using namespace std;
using i64 = long long;
using i128 = __int128;
using uint = unsigned int;
using u64 = unsigned long long;
using u128 = unsigned __int128;
using vec = vector<int>;
const int N = 16 << 4;

int n, m, a[N], b[N], l, r, q[N], ans;

void mian() {
  cin >> n >> m, ans = -1;
  F(i, 1, n) cin >> a[i];
  F(i, 1, m) cin >> b[i];
  F(s, 0, (1 << n - m) - 1) {
    l = n << 2, r = l + n - 1;
    F(i, 1, n) q[l + i - 1] = a[i];
    F(i, 1, n - m)
      if (s >> i - 1 & 1) q[l - 1] = q[r] ^ q[r - 1], --l, r -= 2;
      else q[r + 1] = q[l] ^ q[l + 1], ++r, l += 2;
    bool flag = 1;
    F(i, 1, m) if (b[i] != q[l + i - 1]) flag = 0;
    if (flag) { ans = s; break; }
  }
  if (ans < 0) cout << "No\n";
  else {
    cout << "Yes\n";
    F(i, 1, n - m) cout << 1 + (ans >> i - 1 & 1) << " ";
    cout << "\n";
  }
}

int main() {
  freopen("night.in", "r", stdin);
  freopen("night.out", "w", stdout);
  ios::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);
  int cid, _; cin >> cid >> _; while (_--) mian();
  return 0;
}