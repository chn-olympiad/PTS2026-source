#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e3 + 100;
int n, a[MAXN];
set<int> tree[MAXN];

bool dfs(int u, int fa, int v, int &ans) {
    if (u == v) {
        ans = a[u];
        return true;
    }
    for (int to : tree[u]) {
        if (to != fa) {
            if (dfs(to, u, v, ans)) {
                ans ^= a[u];
                return true;
            }
        }
    }
    return false;
}

signed main() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    int m;
    cin >> m;
    while (m--) {
        int op;
        cin >> op;
        if (op == 1) {
            int x, y;
            cin >> x >> y;
            tree[x].insert(y);
            tree[y].insert(x);
        } else if (op == 2) {
            int x, y;
            cin >> x >> y;
            tree[x].erase(y);
            tree[y].erase(x);
        } else if (op == 3) {
            int x, y;
            cin >> x >> y;
            a[x] = y;
        } else if (op == 4) {
            int x, y;
            cin >> x >> y;
            int ans = 0;
            if (dfs(x, 0, y, ans)) {
                cout << ans << '\n';
            } else {
                cout << -1 << '\n';
            }
        }
    }
}