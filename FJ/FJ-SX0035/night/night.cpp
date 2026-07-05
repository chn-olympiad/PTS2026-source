#include <bits/stdc++.h>

using std::cin;
using std::cout;
using std::cerr;

using i64 = long long;

const int N = 255;

int dq[N], a[N], b[N], n, m;

void solve1() {
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];
    if (n < m) return cout << "No\n", void();
    for (int i = 0; i < 1 << n - m; i++) {
        int l = 50, r = 50 + n - 1;
        for (int j = l; j <= r; j++) dq[j] = a[j - l];
        for (int o = 0; o < n - m; o++) {
            if (i >> o & 1) {
                dq[--l] = dq[r] ^ dq[r - 1];
                r -= 2;
            } else {
                dq[++r] = dq[l] ^ dq[l + 1];
                l += 2;
            }
        }
        bool ok = true;
        for (int j = l; j <= r; j++) ok &= dq[j] == b[j - l];
        if (ok) {
            cout << "Yes\n";
            for (int o = 0; o < n - m; o++) cout << (i >> o & 1) + 1 << " ";
            cout << "\n";
            return;
        }
    }
    cout << "No\n";
}

void solve2() {
    cin >> n >> m;
    int s = 0;
    for (int i = 0; i < n; i++) cin >> a[i], s ^= a[i];
    for (int i = 0; i < m; i++) cin >> b[i];
    if (s != b[0]) return cout << "No\n", void();
    cout << "Yes\n";
    for (int i = 1; i < n; i++) cout << "1 ";
    cout << "\n";
}

void solve3() {
    cin >> n >> m;
    int s1 = 0;
    for (int i = 0; i < n; i++) cin >> a[i], s1 ^= a[i];
    for (int i = 0; i < m; i++) cin >> b[i];
    if (n < m) return cout << "No\n", void();
    int s = 0;
    for (int i = 0; i + 1 < n; i++) {
        s ^= a[i];
        if (s == b[0] && (s1 ^ s) == b[1] || s == b[1] && (s1 ^ s) == b[0]) {
            cout << "Yes\n";
            for (int i = 0; i + 1 < n - m; i++) cout << "1 ";
            cout << "\n";
            return;
        }
    }
    cout << "No\n";
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    while (t--) {
        if (c <= 2) solve1();
        else if (c <= 3) solve2();
        else solve3();
    }
}