#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int c, t, n, m, a[N], b[N], p[N], ans[N];
bool check() {
    deque<int> q;
    for (int i = 1; i <= n; i++) q.push_back(a[i]);
    for (int i = 1; i <= n - m; i++) {
        if(p[i] == 1) {
            int x = q.front(); q.pop_front();
            int y = q.front(); q.pop_front();
            q.push_back(x ^ y);
        } else {
            int x = q.back(); q.pop_back();
            int y = q.back(); q.pop_back();
            q.push_front(x ^ y);
        }
    }
    for (int i = 1; i <= m; i++) {
        if(b[i] != q.front()) return 0;
        q.pop_front();
    } return 1;
}
void dfs(int u, int mx) {
    if(u == mx + 1) {
        if(check()) {
            for (int i = 1; i <= mx; i++) ans[i] = p[i];
        }
        return;
    }
    p[u] = 1;
    dfs(u + 1, mx);
    p[u] = 2;
    dfs(u + 1, mx);
    p[u] = 0;
}
void solve() {
    cin >> n >> m;
    int sum = 0;
    for (int i = 1; i <= n; i++) cin >> a[i], sum ^= a[i];
    for (int i = 1; i <= m; i++) cin >> b[i];
    if(1 <= c && c <= 2) {
        if(n == m && check()) {
            cout << "Yes\n\n";
            return;
        }
        ans[1] = 0;
        dfs(1, n - m);
        if(ans[1]) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << ans[i] << " ";
            cout << "\n";
        } else cout << "No\n";
    }
    else if(c == 3) {
        if(sum == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) {
                cout << "1 ";
            } cout << '\n';
        } else cout << "No\n";
    }
    else if(4 <= c && c <= 6) {
        bool flag = 0; int O = 0;
        for (int i = 1; i <= n; i++) O ^= a[i];
        for (int i = 0; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                int o = 0; stack<int> p, q;
                for (int k = i + 1; k < j; k++) o ^= a[k];
                int o2 = O ^ o;
                if((j - 1 - (i + 1) + 1) % 3 == 0) continue;
                for (int k = i; k >= 1; k--) p.push(a[k]);
                for (int k = j; k <= n; k++) q.push(a[k]);
                for (int k = 1; k <= n; k++) ans[k] = 0;
                int cnt = 0;
                while(q.size() + p.size() > 1) {
                    if(p.size() >= 2) {
                        ans[++ cnt] = 1;
                        int x = p.top(); p.pop();
                        int y = p.top(); p.pop();
                        q.push(x ^ y);
                    }
                    else if(q.size() >= 2) {
                        ans[++ cnt] = 2;
                        int x = q.top(); q.pop();
                        int y = q.top(); q.pop();
                        p.push(x ^ y);
                    } else break;
                }
                if(q.size() + p.size() != 1) continue;
                if(p.size() == 1) {
                    int l = 0, r = j - 1 - (i + 1) + 1;
                    while(l + r > 1) {
                        if(l >= 2) ans[++ cnt] = 1, l -= 2, r ++;
                        else if(r >= 2) ans[++ cnt] = 2, l ++, r -= 2;
                        else break;
                    }
                    if(l + r != 1) continue;
                    if(l && o == b[1] && o2 == b[2]) {
                        flag = 1;
                    } else if(r && o == b[2] && o2 == b[1]) flag = 1;
                }
                else {
                    int l = j - 1 - (i + 1) + 1, r = 0;
                    while(l + r > 1) {
                        if(l >= 2) ans[++ cnt] = 1, l -= 2, r ++;
                        else if(r >= 2) ans[++ cnt] = 2, l ++, r -= 2;
                        else break;
                    }
                    if(l + r != 1) continue;
                    if(l && o == b[1] && o2 == b[2]) {
                        flag = 1;
                    } else if(r && o == b[2] && o2 == b[1]) flag = 1;
                }
                if(flag) break;
            }
            if(flag) break;
        }
        if(!flag) cout << "No\n";
        else {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << ans[i] << " ";
            cout << '\n';
        }
    }
    else {
        int x = 0, y = 0;
        for (int i = 1; i <= n; i++) x ^= a[i];
        for (int i = 1; i <= m; i++) y ^= b[i];
        if(x == y) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++) cout << "1 ";
            cout << '\n';
            return;
        } else cout << "No\n";
    }
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> c >> t;
    while(t --) solve();
    return 0;
}
