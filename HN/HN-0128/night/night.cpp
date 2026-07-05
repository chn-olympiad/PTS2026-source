#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int N = 260;

int c, T, n, m, a[N], b[N], op[N];
bool if_get;
deque<int> dq;

void dfs(int t) {
    if (if_get) return ;
    if (t == n - m + 1) {
        bool flag = 1;
        for (int i = 1; i <= m; i++) flag &= b[i] == dq[i - 1];
        if (flag) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << op[i] << ' ';
            cout << '\n';
            if_get = 1;
        }
        return ;
    }
    int x = dq[0], y = dq[1];
    dq.pop_front(), dq.pop_front();
    dq.push_back(x ^ y), op[t] = 1, dfs(t + 1);
    dq.pop_back(), dq.push_front(y), dq.push_front(x);

    x = dq.back(), dq.pop_back();
    y = dq.back(), dq.pop_back();
    dq.push_front(x ^ y), op[t] = 2, dfs(t + 1);
    dq.pop_front(), dq.push_back(y), dq.push_back(x);
}

void Solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (c <= 2) {
        for (int i = 1; i <= n; i++) dq.push_back(a[i]);
        if_get = 0, dfs(1);
        if (!if_get) cout << "No\n";
        dq.clear();
    } else if (c == 3) {
        int s = 0;
        for (int i = 1; i <= n; i++) s ^= a[i];
        if (s == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
            cout << '\n';
        } else cout << "No\n";
    } else {
        int s = 0;
        for (int i = 1; i <= n; i++) s ^= a[i];
        for (int i = 1; i <= m; i++) s ^= b[i];
        if (!s) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << 1 << ' ';
            cout << '\n';
        } else cout << "No\n";
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> c >> T;
    while (T--) Solve();
    return 0;
}