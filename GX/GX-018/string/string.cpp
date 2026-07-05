#include <bits/stdc++.h>

using namespace std;

using i64 = long long;
using u64 = unsigned long long;

constexpr int mod = 998244353;
constexpr int N = 5e3 + 6;

i64 n, k;
string s;

void solve() {
    cin >> n >> k;
    cin >> s;
    int c = k - n + 2;
    i64 m = n;
    while ((1 + m) * m / 2 - m < c) {
        i64 p = c - (1 + m) * m / 2 - m;
        if (p <= m - n + 1) {
            for (int i = 1; i < p; i++) {
                cout << 0;
            }
            cout << s;
            for (int i = p + n; i <= m; i++) {
                cout << 0;
            }
            return;
        }
        m++;
    }
    cout << "Impossible\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    // freopen("string.in", "r", stdin);
    // freopen("string.out", "w", stdout);

    int c, t;
    cin >> c >> t;
    while (t--) {
        solve();
    }

    return 0;
}