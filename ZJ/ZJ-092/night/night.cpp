#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

constexpr int N = 250 + 5;

int sub_id, T;
int n, m, pool[N << 1], b[N], cnt_now[30], cnt_goal[30];
int* a = pool + N;

inline void add(int val) {
  for (int i = 0; i < 30; ++i) {
    cnt_now[i] += (val >> i & 1);
  }
}
inline void del(int val) {
  for (int i = 0; i < 30; ++i) {
    cnt_now[i] -= (val >> i & 1);
  }
}

vector<int> real_ans;

unordered_map<ull, bool> mp;

bool brute_force(int l, int r, int cn) {
  // vector<int> tmp(cn);
  ull value = 0;
  for (int i = l; i <= r - 1; ++i) {
    value = value * 131 + a[i];
  }
  auto& mp_v = mp[value];
  if (mp_v) return false;
  mp_v = true;


  for (int i = 0; i < 30; ++i) {
    if (cnt_now[i] < cnt_goal[i]) return false;
    if ((cnt_now[i] - cnt_goal[i]) / 2 > cn - m) return false;
  }


  if (cn == m) {
    for (int i = 1; i <= m; ++i) {
      if (b[i] != a[i - 1 + l]) return false;
    }
    cout << "Yes\n";
    for (int x : real_ans) {
      cout << x << ' ';
    }
    cout << '\n';
    return true;
  }
  
  int u = a[l] ^ a[l + 1];
  del(a[l]), del(a[l + 1]), add(u), swap(u, a[r + 1]);
  real_ans.push_back(1);
  if (brute_force(l + 2, r + 1, cn - 1)) return true;
  add(a[l]), add(a[l + 1]), swap(u, a[r + 1]), del(u);
  real_ans.pop_back();

  int v = a[r] ^ a[r - 1];
  del(a[r]), del(a[r - 1]), add(v), swap(v, a[l - 1]);
  real_ans.push_back(2);
  if (brute_force(l - 1, r - 2, cn - 1)) return true;
  add(a[r]), add(a[r - 1]), swap(v, a[l - 1]), del(v);
  real_ans.pop_back();

  return false;

}

void solve_main() {
  unordered_map<ull, bool>{}.swap(mp);
  real_ans.clear();
  cin >> n >> m;
  int suma = 0, sumb = 0;
  for (int i = 1; i <= n; ++i) {
    cin >> a[i];
    suma ^= a[i];
  }
  for (int i = 1; i <= m; ++i) {
    cin >> b[i];
    sumb ^= b[i];
  }
  if (suma != sumb) {
    cout << "No\n";
    return;
  }
  if (m == 1) {
    cout << "Yes\n";
    for (int i = 1; i <= n - m; ++i) {
      cout << "1 ";
    }
    cout << '\n';
    return;
  }

  for (int i = 0; i < 30; ++i) {
    cnt_now[i] = 0;
    cnt_goal[i] = 0;
    for (int j = 1; j <= n; ++j) {
      cnt_now[i] += (a[j] >> i & 1);
    }
    for (int j = 1; j <= m; ++j) {
      cnt_goal[i] += (b[j] >> i & 1);
    }
    if (cnt_now[i] % 2 != cnt_goal[i] % 2) {
      cout << "No\n";
      return;
    }
  }

  if (!brute_force(1, n, n)) {
  // cerr << mp.size() << '\n';
    cout << "No\n";
    return;
  }
}

int main() {
  assert(freopen("night.in", "r", stdin));
  assert(freopen("night.out", "w", stdout));
  cin.tie(nullptr)->sync_with_stdio(false);
  cin >> sub_id >> T;
  while (T--) {
    solve_main();
    cout.flush();
  }
  return 0;
}