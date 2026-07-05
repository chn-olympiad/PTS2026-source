#include <bits/stdc++.h>
using namespace std;
const int N = 205, K = 3005;
int id, t, n, k;
string c, s;
bool check(string t) {
    int flag = 0, cnt = 0;
    for (int i = 0; i < (int)t.size(); i++) {
        int now = 1;
        for (int j = 0; j < n; j++) now &= (t[i + j] == c[j]);
        if(now) flag = 1;
        for (int j = i; j < (int)t.size(); j++) {
            now = 0;
            for (int k = 0; k < min(n, j - i + 1); k++) {
                if(c[k] > t[i + k]) { now = 1; break; }
                if(c[k] < t[i + k]) { now = -1; break; }
            }
            if(now == 0 && j - i + 1 < n) now = 1;
            if(now == 1) {
                cnt ++;
            }
        }
    } return cnt == k && flag;
}
void dfs(int u, int mx, string t) {
    if(u == mx + 1) {
        if(check(t)) s = t;
        return;
    }
    dfs(u + 1, mx, t + "0");
    dfs(u + 1, mx, t + "1");
}
int g[K], w[K], G[K][2];
string f[K], F[K][2];
void solve() {
    cin >> n >> k >> c;
    if(1 <= id && id <= 3) {
        for (int i = n; i <= 15; i++) {
            s = "";
            dfs(1, i, "");
            if(s != "") {
                cout << s << '\n';
                return;
            }
        }
        cout << "Impossible\n";
    }
    if(4 <= id && id <= 6) {
        for (int i = 1; i <= k; i++) {
            w[i] = 0;
            for (int j = 1; j <= min(i, n - 1); j++) w[i] += i - j + 1;
        }
        for (int i = 1; i <= k; i++) f[i] = "", g[i] = 1e9;
        for (int j = n; w[j] <= k; j++) {
            for (int i = 1; i <= j; i++) f[w[j]] += "0";
            g[w[j]] = j;
        }
        for (int i = 1; i <= k; i++) {
            if(g[i] == 1e9) continue;
            for (int j = 1; i + w[j] <= k; j++) {
                int o = i + w[j];
                if(g[o] > g[i] + j + 1) {
                    g[o] = g[i] + j + 1;
                    f[o] = f[i] + "1";
                    for (int p = 1; p <= j; p++) f[o] += "0";
                }
            }
        }
        if(g[k] == 1e9) cout << "Impossible\n";
        else cout << f[k] << '\n';
    }
    if(7 <= id && id <= 9) {
        if(n * (n + 1) / 2 - 1 > k) { cout << "Impossible\n"; return; }

    }
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> id >> t;
    while(t --) solve();
    return 0;
}
