#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
namespace Sub1 {
    const int MAXN = 20;
    int n, m, a[MAXN], b[MAXN];
    void solve() {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        for (int i = 1; i <= m; i++) {
            cin >> b[i];
        }
        int ans = -1;
        for (int i = 0; i < (1 << (n - m)); i++) {
            list<int> l;
            for (int j = 1; j <= n; j++) {
                l.push_back(a[j]);
            }
            for (int j = 0; j < n - m; j++) {
                if ((i >> j) & 1) {
                    int a = l.back();
                    l.pop_back();
                    int b = l.back();
                    l.pop_back();
                    l.push_front(a ^ b);
                } else {
                    int a = l.front();
                    l.pop_front();
                    int b = l.front();
                    l.pop_front();
                    l.push_back(a ^ b);
                }
            }
            bool flg = true;
            for (int j = 1; j <= m && flg; j++) {
                if (l.front() != b[j]) {
                    flg = false;
                }
                l.pop_front();
            }
            if (flg) {
                ans = i;
                break;
            }
        }
        if (ans == -1) {
            cout << "No\n";
        } else {
            cout << "Yes\n";
            for (int i = 0; i < n - m; i++) {
                cout << ((ans >> i) & 1) + 1 << ' ';
            }
            cout << '\n';
        }
    }
};
namespace Sub2 {
    const int MAXN = 255;
    int n, m, a[MAXN], b[MAXN];
    void solve() {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        for (int i = 1; i <= m; i++) {
            cin >> b[i];
        }
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            sum ^= a[i];
        }
        if (sum == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) {
                cout << "1 ";
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    }
};
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int c, t;
    cin >> c >> t;
    if (c == 0 || (1 <= c && c <= 2)) {
        while (t--) {
            Sub1::solve();
        }
    } else if (c == 3) {
        while (t--) {
            Sub2::solve();
        }
    }
    return 0;
}