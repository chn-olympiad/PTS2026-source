# include <bits/stdc++.h>
using namespace std;
const int MAXN = 260;
int c, T, n, m, a[MAXN], b[MAXN];
deque <int> q;
void solve() {
    for (int i = 0; i < (1 << n - m); i++) {
        // if (!i) continue;
    q.clear();
    for (int i = 1; i <= n; i++) {
        q.push_back(a[i]);
    }
        for (int j = 1; j<= n - m; j++) {
            if ((i >> j - 1) & 1) {
                int x = q.back(); q.pop_back();
                x ^= q.back(); q.pop_back();
                q.push_front(x);
            } else {

                int x = q.front(); q.pop_front();
                x ^= q.front(); q.pop_front();
                q.push_back(x);
            }
        }
        bool flag = 1;
        for (int i = 1; i <= m; i++) {
            if (b[i] != q.front()) {
                // cout << q.front() << " " ;
                flag = 0;
            }
            q.pop_front();
        }
        // cout << endl ;
        if (flag) {
            cout << "Yes"  << endl;
            for (int j = 1; j <= n - m; j++) {
                cout << ((i >> (j - 1) & 1) + 1) << " "  ;
            }
            cout << endl; 
            return ;
        }
    }
    cout << "No" << endl ;
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> c >> T;
    while (T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        if (m == 1) {
            int sum = 0;
            for (int i = 1; i <=n; i++) {
                sum ^= a[i];
            }
            if (sum == b[1]) {
                cout << "Yes" << endl ;
                for (int i = 1; i <= n - m; i++) {
                    cout << 1 << " " ;
                }
                cout << endl ;
            } else {
                cout << "No" << endl ;
            }
        }
        solve();
    }
    return 0;
}