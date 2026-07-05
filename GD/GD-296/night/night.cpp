#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i, s, t) for (int i = s; i <= t; i++)
#define pre(i, s, t) for (int i = s; i >= t; i--)
const int N = 252;
int n, m, b[N];
deque<int> a;
vector<int> op;
int dfs(int u) {
    if (u == n - m) {
        int i = 0;
        for (int x : a) if (x != b[++i]) return 0;
        cout << "Yes\n";
        for (int x : op) cout << x << ' ';
        cout << '\n';
        return 1;
    }
    int x = a.front(); a.pop_front();
    int y = a.front(); a.pop_front();
    a.push_back(x ^ y), op.push_back(1);
    if (dfs(u + 1)) return 1;
    a.pop_back(), a.push_front(y), a.push_front(x), op.pop_back();
    x = a.back(), a.pop_back();
    y = a.back(), a.pop_back();
    a.push_front(x ^ y), op.push_back(2);
    if (dfs(u + 1)) return 1;
    a.pop_front(), a.push_back(y), a.push_back(x), op.pop_back();
    return 0;
}
void sol() {
    cin >> n >> m, a.clear(), op.clear();
    rep(i, 1, n) {
        int x; cin >> x;
        a.push_back(x);
    }
    rep(i, 1, m) cin >> b[i];
    if (!dfs(0)) cout << "No\n";
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c, T; cin >> c >> T;
    while (T--) sol();
    return 0;
}