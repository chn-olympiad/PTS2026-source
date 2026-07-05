#include <bits/stdc++.h>
using namespace std;
constexpr int N = 300;
int n, m;
int a[N], b[N], c[3 * N];
bool ok;
int ans[N];
void dfs(int x) {
    if (ok) return ;
    if (x > n - m) {
        int l = n + 1, r = 2 * n;
        for (int i = 1; i <= n; i++) c[n + i] = a[i];
        for (int i = 1; i <= n - m; i++) {
            if (ans[i] == 1) {
                r++;
                c[r] = c[l] ^ c[l + 1];
                l += 2;
            } else {
                l--;
                c[l] = c[r] ^ c[r - 1];
                r -= 2;
            }
        }
        for (int i = 1; i <= m; i++) if (b[i] != c[l + i - 1]) return ;
        ok = 1;
        cout << "Yes\n";
        for (int i = 1; i <= n - m; i++) cout << ans[i] << " ";
        cout << "\n";
        return ;
    }
    ans[x] = 1;
    dfs(x + 1);
    ans[x] = 2;
    dfs(x + 1);
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if (m == 1) {
        int val = 0;
        for (int i = 1; i <= n; i++) val ^= a[i];
        if (b[1] != val) {
            cout << "No\n";
        } else {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << "1 ";
            cout << "\n";
        }
        return ;
    }
    ok = 0;
    dfs(1);
    if (!ok) {
        cout << "No\n";
    }
}
int main() {
    ios::sync_with_stdio(false), cin.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    while (T--) solve();
}