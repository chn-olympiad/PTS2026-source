#include <bits/stdc++.h>
using namespace std;
int n, m, a[10005], b[10005], ok = 0;
deque<int> now;
vector<int> ans;
void dfs() {
    if (ok)
        return ;
    if (now.size() == m) {
        for (int i = 0; i < m; i++) {
            if (now[i] ^ b[i + 1])
                return ;
        }
        cout << "Yes\n";
        for (auto x : ans)
            cout << x << ' ';
        cout << '\n';
        ok = 1;
        return ;
    }
    int fst = now[0], scd = now[1];
    ans.push_back(1);
    now.pop_front(), now.pop_front();
    now.push_back(fst ^ scd);
    dfs();
    now.pop_back();
    now.push_front(scd), now.push_front(fst);
    ans.pop_back();
    ans.push_back(2);
    fst = now.back(), scd = now[now.size() - 2];
    now.pop_back(), now.pop_back();
    now.push_front(fst ^ scd);
    dfs();
    now.pop_front();
    now.push_back(scd), now.push_back(fst);
    ans.pop_back();
}
void solve() {
    cin >> n >> m;
    now.clear();
    for (int i = 1; i <= n; i++)
        cin >> a[i], now.push_back(a[i]);
    for (int i = 1; i <= m; i++)
        cin >> b[i];
    ok = 0;
    dfs();
    if (!ok)
        cout << "No\n";
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T >> T;
    while (T--)
        solve();
    return 0;
}