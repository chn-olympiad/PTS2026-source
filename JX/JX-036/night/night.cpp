#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN = 255;
int n, m;
int a[MAXN], b[MAXN];

void work() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (n <= 16 && m <= 16) {
        for (int mask = 0; mask < (1 << n - m); mask++) {
            deque<int> dq;
            for (int i = 1; i <= n; i++) dq.push_back(a[i]);
            for (int i = 0; i < (n - m); i++) {
                if (mask >> i & 1) {
                    int u = dq.front();
                    dq.pop_front();
                    int v = dq.front();
                    dq.pop_front();
                    dq.push_back(u ^ v);
                } else {
                    int u = dq.back();
                    dq.pop_back();
                    int v = dq.back();
                    dq.pop_back();
                    dq.push_front(u ^ v);
                }
            }
            bool flag = true;
            for (int i = 1; i <= m; i++) {
                if (dq.front() != b[i]) {
                    flag = false;
                    break;
                } else {
                    dq.pop_front();
                }
            }
            if (flag) {
                cout << "Yes" << endl;
                for (int i = 0; i < (n - m); i++) {
                    cout << (mask >> i & 1) + 1 << " ";
                }
                cout << endl;
                return;
            }
        }
        cout << "No" << endl;
        return;
    }
    if (m == 1) {
        int tt = 0;
        for (int i = 1; i <= n; i++) tt ^= a[i];
        if (tt != b[1]) {
            cout << "No" << endl;
        } else {
            cout << "Yes" << endl;
            for (int i = 1; i <= n - m; i++) {
                cout << 1 << " ";
            }
            cout << endl;
        }
        return;
    }
    cout << "No" << endl;
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int c, t;
    cin >> c >> t;
    while (t--) work();

    return 0;
}