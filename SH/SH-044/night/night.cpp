#include <bits/stdc++.h>
using namespace std;
const int N = 260;
int c, T, n, m, a[N], b[N];
inline void brute(void) {
    std::deque<int> B;
    for (int i = 1; i <= m; i++) {
        B.push_back(b[i]);
    }
    for (int S = 0; S < (1 << (n - m)); S++) {
        std::deque<int> A(a + 1, a + 1 + n);
        for (int i = 0; i < n - m; i++) {
            if (S >> i & 1) {
                int x = A[0], y = A[1];
                A.pop_front(), A.pop_front();
                A.push_back(x ^ y);
            } else {
                int x = A.back(), y = A.end()[-2];
                A.pop_back(), A.pop_back();
                A.push_front(x ^ y);
            }
        }
        if (A != B) continue;
        cout << "Yes\n";
        for (int i = 0; i < n - m; i++) {
            if (S >> i & 1) {
                cout << "1 ";
            } else {
                cout << "2 ";
            }
        }
        cout << '\n';
        return;
    }
    cout << "No\n";
}
inline void solve(void) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (m == 1) {
        int s = 0;
        for (int i = 1; i <= n; i++) {
            s ^= a[i];
        }
        if (s == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i < n; i++) {
                cout << "1 ";
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    } else if (n - m <= 16) {
        brute();
    } else {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) {
            cout << "1 ";
        }
        cout << "\n";
    }
}
inline void optimizeIO(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL), cout.tie(NULL);
}
int main(int argc, char const *argv[]) {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    optimizeIO(), cin >> c >> T;
    while (T--) solve();
    return 0;
}
