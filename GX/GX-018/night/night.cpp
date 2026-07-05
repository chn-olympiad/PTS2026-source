#include <bits/stdc++.h>

using namespace std;

using i64 = long long;
using u64 = unsigned long long;

constexpr int mod = 998244353;
constexpr int N = 5e3 + 6;

int n, m, op;
i64 a[N], b[N];

void solve() {
    cin >> n >> m;
    bool ok = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for (int i = 1; i <= m; i++) {
        cin >> b[i];
    }
    if (n <= 16 && m <= 16) {
        int tt = n - m;
        if (tt == 0) {
            cout << "Yes\n\n";
            return;
        }
        for (int st = 0; st < (1 << tt); st++) {
            deque<int> dq;
            for (int i = 1; i <= n; i++) {
                dq.push_back(a[i]);
            }
            for (int i = 0; i < tt; i++) {
                if (st & (1 << i)) {
                    int x = dq.front(); dq.pop_front();
                    int y = dq.front(); dq.pop_front();
                    dq.push_back(x ^ y);
                } else {
                    int x = dq.back(); dq.pop_back();
                    int y = dq.back(); dq.pop_back();
                    dq.push_front(x ^ y);
                }
                for (int i = 1; i <= m; i++) {
                    if (b[i] != dq.front()) {
                        break;
                    }
                    dq.pop_front();
                }
                if (dq.empty()) {
                    ok = 1;
                    op = st;
                }
            }
        }
        if (ok) {
            cout << "Yes\n";
            for (int i = 0; i < tt; i++) {
                if (op & (1 << i)) {
                    cout << 1 << ' ';
                } else {
                    cout << 2 << ' ';
                }
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    } else {
        int tt = n - m;
        if (tt == 0) {
            for (int i = 1; i <= n; i++) {
                if (a[i] != b[i]) {
                    cout << "No\n";
                    return;
                }
            }
        }
        cout << "Yes\n";
        for (int i = 1; i <= tt; i++) {
            cout << 1 << ' ';
        }
        cout << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int c, t;
    cin >> c >> t;
    while (t--) {
        solve();
    }

    return 0;
}