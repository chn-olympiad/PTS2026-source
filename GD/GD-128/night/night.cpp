#include <bits/stdc++.h>
#define IOS ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
using namespace std;
const int N = 260;
int cid, T, n, m, a[N], b[N];
void bf() {
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= m; i++)
        cin >> b[i];
    if (n == m) {
        for (int i = 1; i <= n; i++)
            if (a[i] != b[i]) {
                cout << "No\n";
                return;
            }
        cout << "Yes\n\n";
        return;
    }
    for (int s = 0; s < 1 << n - m; s++) {
        vector<int> v1, v2;
        v1.clear(), v2.clear();
        for (int i = 1; i <= n; i++)
            v1.push_back(a[i]);
        for (int i = 0; i < n - m; i++) {
            v2.clear();
            if (s >> i & 1) {
                int ed = (*v1.rbegin()) ^ (*++v1.rbegin());
                v2.push_back(ed);
                for (int i = 0; i < v1.size() - 2; i++)
                    v2.push_back(v1[i]);
            } else {
                int bg = v1[0] ^ v1[1];
                for (int i = 2; i < v1.size(); i++)
                    v2.push_back(v1[i]);
                v2.push_back(bg);
            }
            swap(v1, v2);
        }
        bool flag = true;
        for (int i = 0; i < v1.size(); i++) {
            if (v1[i] != b[i + 1])
                flag = false;
        }
        if (flag) {
            cout << "Yes\n";
            for (int i = 0; i < n - m; i++)
                cout << (s >> i & 1) + 1 << " ";
            cout << "\n";
            return;
        }
    }
    cout << "No\n";
}
void solve() {
    int sx = 0, sy = 0, x, y;
    for (int i = 1; i <= n; i++) {
        cin >> x;
        sx ^= x;
    }
    for (int i = 1; i <= m; i++) {
        cin >> y;
        sy ^= y;
    }
    if (sx != sy) {
        cout << "No\n";
    } else {
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++)
            cout << "1 ";
        cout << "\n";
    }
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    IOS;
    cin >> cid >> T;
    while (T--) {
        cin >> n >> m;
        n - m <= 19 ? bf() : solve();
    }
    return 0;
}