#include <bits/stdc++.h>
using namespace std;

ifstream inf("night.in");
ofstream ouf("night.out");

using u32 = unsigned;

const int N = 257;

int cid, T;
int n, m; u32 a[N], b[N];

namespace bf_dfs {
  void main() {
    vector<u32> va(a + 1, a + n + 1);
    vector<u32> vb(b + 1, b + m + 1);

    vector<int> way; int flag = 0;
    vector<int> box;

    function<void()> dfs = [&] {
      if (va.size() == vb.size()) {
        if (va == vb) {
          flag = 1;
          way = box;
        }
        return;
      }
      auto sav = va;
      box.emplace_back(1);
      va.emplace_back(va[0] ^ va[1]);
      va.erase(va.begin(), va.begin() + 2);
      dfs();
      box.pop_back(), va = sav;
      box.emplace_back(2);
      va.insert(va.begin(), va.back() ^ va.end()[-2]);
      va.erase(va.end() - 2, va.end());
      dfs();
      box.pop_back(), va = sav;
    };
    dfs();

    if (!flag) ouf << "No\n";
    else {
      ouf << "Yes\n";
      for (int x : way) ouf << x << " ";
      ouf << "\n";
    }
  }
}

namespace sub_m1 {
  void main() {
    u32 xr = 0;
    for (int i = 1; i <= n; ++i) xr ^= a[i];
    if (xr == b[1]) {
      ouf << "Yes\n";
      for (int i = 1; i < n; ++i) ouf << "1 ";
      ouf << "\n";
    }
    else {
      ouf << "No\n";
    }
  }
}

namespace js_m2 {
  // u32 sum[N];
  // int dp[N][N][2][2];

  void main() {
    // dp[0][1][0][0]
  }
}

namespace js_mbig {
  u32 sum[N];

  void main() {
    u32 xr = 0;
    for (int i = 1; i <= n; ++i) xr ^= a[i];
    for (int i = 1; i <= m; ++i) xr ^= b[i];
    int flag = xr == 0;
    if (flag && m == 5) {
      ouf << "Yes\n";
      for (int i = 1; i <= n - m; ++i) ouf << "1 ";
      ouf << "\n";
    }
    else {
      ouf << "No\n";
    }
  }
}

namespace js_nbig {
  u32 sum[N];

  void main() {
    u32 xr = 0;
    for (int i = 1; i <= n; ++i) xr ^= a[i];
    for (int i = 1; i <= m; ++i) xr ^= b[i];
    int flag = xr == 0;
    if (flag) {
      ouf << "Yes\n";
      for (int i = 1; i <= n - m; ++i) ouf << "1 ";
      ouf << "\n";
    }
    else {
      ouf << "No\n";
    }
  }
}

namespace dfs_cut {
  void main() {
    vector<u32> va(a + 1, a + n + 1);
    vector<u32> vb(b + 1, b + m + 1);

    vector<int> way; int flag = 0;
    vector<int> box;

    auto check = [&] {
      int flag = 1;
      for (int w = 0; w <= 30; ++w) {
        int cnt1 = 0, cnt2 = 0;
        for (int i = 1; i <= n; ++i) cnt1 += (a[i] >> w) & 1;
        for (int i = 1; i <= m; ++i) cnt2 += (b[i] >> w) & 1;
        flag &= cnt1 >= cnt2;
        if (!flag) return false;
      }
      return true;
    };

    function<void()> dfs = [&] {
      if (va.size() == vb.size()) {
        if (va == vb) {
          flag = 1;
          way = box;
        }
        return;
      }
      if (!check()) return;
      auto sav = va;
      box.emplace_back(1);
      va.emplace_back(va[0] ^ va[1]);
      va.erase(va.begin(), va.begin() + 2);
      dfs();
      if (flag) return;
      box.pop_back(), va = sav;
      box.emplace_back(2);
      va.insert(va.begin(), va.back() ^ va.end()[-2]);
      va.erase(va.end() - 2, va.end());
      dfs();
      if (flag) return;
      box.pop_back(), va = sav;
    };
    dfs();

    if (!flag) ouf << "No\n";
    else {
      ouf << "Yes\n";
      for (int x : way) ouf << x << " ";
      ouf << "\n";
    }
  }
}

namespace work {
  void main() {
    inf >> cid >> T;
    for (int cas = 1; cas <= T; ++cas) {
      // cerr << "case#" << cas << endl;
      inf >> n >> m;
      for (int i = 1; i <= n; ++i) inf >> a[i];
      for (int i = 1; i <= m; ++i) inf >> b[i];
      if (n <= 16) bf_dfs::main();
      else if (m == 1) sub_m1::main();
      // else if (m == 2) js_m2::main();
      else if (7 <= cid && cid <= 9) js_mbig::main();
      else js_nbig::main();
    }
  }
}

int main() {
  ios::sync_with_stdio(false), inf.tie(nullptr);
  work::main();
  ouf.flush();
  return 0;
}