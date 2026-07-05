#include <bits/stdc++.h>
// #define int long long
using namespace std;
typedef long long ll;
int cas, T, n, m, a[255], b[255];
deque<int> dq;
vector<int> vec;
bool dfs() {
    if ((int)dq.size() == m) {
        if (equal(dq.begin(), dq.end(), b + 1)) {
            cout << "Yes\n";
            for (int &x : vec) cout << x << " ";
            cout << "\n";
            return 1;
        }
        return 0;
    }
    vec.push_back(1);
    int x = dq.front(); dq.pop_front();
    int y = dq.front(); dq.pop_front();
    dq.push_back(x ^ y);
    if (dfs()) return 1;
    dq.pop_back();
    dq.push_front(y);
    dq.push_front(x);
    vec.back() = 2;
    x = dq.back(); dq.pop_back();
    y = dq.back(); dq.pop_back();
    dq.push_front(x ^ y);
    if (dfs()) return 1;
    dq.pop_front();
    dq.push_back(y);
    dq.push_back(x);
    vec.pop_back();
    return 0;
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin >> cas >> T;
    while (T--) {
        cin >> n >> m;
        for (int i=1;i<=n;i++) cin >> a[i];
        for (int i=1;i<=m;i++) cin >> b[i];
        if (m == 1) {
            int sum = 0;
            for (int i=1;i<=n;i++) sum ^= a[i];
            if (sum == b[1]) {
                cout << "Yes\n";
                for (int i=m;i<n;i++) cout << "1 ";
                cout << "\n";
            } else cout << "No\n";
        } else {
            dq.assign(a + 1, a + 1 + n);
            vec.clear();
            if (!dfs()) cout << "No\n";
        }
    }
    return 0;
}