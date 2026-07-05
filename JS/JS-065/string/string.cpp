#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 205, M = 3005;
int c, T, n, k, a[N];
int w[M], v[M], f[N][M];
string s, ans = "11111111111111111111";
void dfs(int u) {
    if (u >= n) {
        int cnt = 0; bool fl = false;
        for (int l = 1; l < u; l ++ ) {
            string tmp = "";
            for (int r = l; r < u; r ++ ) {
                tmp += (char)(a[r] + '0');
                if (tmp < s) cnt ++ ;
                if (tmp == s) fl = true;
                if (cnt > k) break;
            }
            if (cnt > k)  break;
        }
        if (fl && cnt == k && (u - 1) < ans.size()) {
            string tmp = "";
            for (int i = 1; i < u; i ++ ) tmp += (char)(a[i] + '0');
            ans = tmp;
        }
    }
    if (u == 16) return ;
    a[u] = 0; dfs(u + 1);
    a[u] = 1; dfs(u + 1);
}
void solve_A() {
    memset(a, 0, sizeof a); ans = "11111111111111111111";
    dfs(1);
    // int cnt = 0;
    // for (int l = 0; l < ans.size(); l ++ ) {
    //     string tmp = "";
    //     for (int r = l; r < ans.size(); r ++ ) {
    //         tmp += ans[r];
    //         if (tmp < s) cout << tmp << '\n', cnt ++ ;
    //     }
    // } cout << cnt << '\n';
    if (ans != "11111111111111111111") cout << ans << '\n';
    else cout << "Impossible\n";
}
void print(int i, int j) {
    if (i < 1 || j < 0) return ;
    if (f[i][j] == f[i][j - w[i]] + v[i]) {
        cout << 1;
        for (int tmp = 1; tmp <= i; tmp ++ ) cout << 0;
        print(i, j - w[i]);
    } else print(i - 1, j);
}
void solve_B() {
    int cnt = n * (n - 1) / 2 + (n - 1);
    if (k < cnt) {cout << "Impossible\n"; return ;}
    if (k == cnt) {cout << s << '\n'; return ;}
    else {
        int delta = k - cnt;
        if (delta % (n - 1) == 0) {
            cout << s;
            for (int i = 1; i <= delta / (n - 1); i ++ ) cout << 0;
            cout << '\n';
        } else {
            k -= cnt;
            for (int i = 1; i < n; i ++ ) w[i] = w[i - 1] + i, v[i] = i + 1;
            int now = 1e18, res; memset(f, 0x3f, sizeof f); f[0][0] = 0;
            for (int i = 1; i < n; i ++ ) {
                for (int j = 0; j <= k; j ++ ) {
                    if (j >= w[i]) f[i][j] = min(f[i][j - w[i]] + v[i], f[i - 1][j]);
                    else f[i][j] = f[i - 1][j];
                }
            }
            for (int add = 0; add <= k / (n - 1); add ++ )
                if (f[n - 1][k - (n - 1) * add] + add < now) res = add, now = f[n - 1][k - (n - 1) * add] + add;
            cout << s; for (int i = 1; i <= res; i ++ ) cout << 0;
            print(n - 1, k - (n - 1) * res); cout << '\n';
        }
    }
}
signed main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> T;
    while (T -- ) {
        cin >> n >> k >> s;
        if (c <= 3) solve_A();
        else if (c >= 4 && c <= 6) solve_B();
        else cout << "Impossible\n";
    }
    return 0;
}
/*
I spent my last hours on this problem.
Tomorrow will be the final competition of me in OI.
*/