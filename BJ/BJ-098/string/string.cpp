#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 205, K = 3005;
int C, _, n, k, lpos, rpos, ans, f[K], pre[K];
string a, tmp;

void dfs (int x, string &s) {
    if (x >= ans) return ;
    if ((int)s.find(a) != -1) {
        int res = 0;
        for (int l = 0; l < x - 1; ++l) {
            int r = l; string tmp0 = "";
            while (r < x - 1) {
                tmp0.push_back(s[r++]);
                if (tmp0 < a) res++;
            }
        }
        if (res == k && ans >= x) ans = x - 1, tmp = s;
    }
    if (x >= ans) return ;
    string tmp0 = s + "0";
    dfs(x + 1, tmp0);
    tmp0 = s + "1";
    dfs(x + 1, tmp0);
}

bool is_square (int t) {
    int tmp0 = sqrt(t);
    if (tmp0 * tmp0 == t) return 1;
    else return 0;
}

void solve () {
    cin >> n >> k >> a;
    if (1 <= C && C <= 3) {
        ans = 16; tmp = "Impossible";
        string tmp0 = ""; dfs(1, tmp0);
        cout << tmp << '\n';
    } else if (4 <= C && C <= 6) {
        int res = (n - 1) * n / 2 + (n - 1);
        if (k < res) cout << "Impossible\n";
        else {
            if ((k - res) % (n - 1) == 0) {
                for (int i = 1; i <= (k - res) / (n - 1) + n; ++i) cout << '0';
                cout << '\n';
            } else {
                for (int i = 0; i <= k; ++i) f[i] = 1e9, pre[i] = 0;
                for (int i = 0; i <= (k - res) / (n - 1); ++i)
                    f[i * (n - 1) + res] = i + n, pre[i * (n - 1) + res] = -1;
                for (int i = res; i <= k; ++i) {
                    for (int j = 1; i + j * (j + 1) / 2 <= k && j <= n - 1; ++j) {
                        int to = i + j * (j + 1) / 2;
                        if (f[to] > f[i] + 1 + j) {
                            f[to] = f[i] + j + 1;
                            pre[to] = j;
                        }
                    }
                }
                int tmp0 = k;
                while (tmp0) {
                    if (pre[tmp0] == -1) {
                        int cnt = (tmp0 - res) / (n - 1) + n;
                        for (int i = 1; i <= cnt; ++i) cout << '0';
                        tmp0 = 0;
                    } else {
                        for (int i = 1; i <= pre[tmp0]; ++i) cout << '0';
                        cout << '1';
                        tmp0 -= pre[tmp0] * (pre[tmp0] + 1) / 2;
                    }
                }
                cout << '\n';
            }
        }
    } else if (7 <= C && C <= 9) {
        int res = n * (n + 1) / 2 - 1, reslen = n, resp = 0, resq = 0; ans = 1e9;
        if (k < res) {
            cout << "Impossible\n";
            return ;
        }
        if (k == res) {
            cout << a << '\n';
            return ;
        }
        int Cnt = ((n == 1) ? k * 2 : (k - res) / (n - 1));
        for (int len = n; len <= n + Cnt; ++len) {
            int now = n * (n - 1) / 2 + (len - n + 1) * (n - 1);
            for (int p = 1; p * (2 * n + 1 + p) / 2 + now <= k; ++p) {
                int tmp0 = (2 * n + p + 1) * p / 2;
                int a1 = n + p;
                int W = 2 * (k - now - tmp0);
                int delta = (2 * a1 - 1) * (2 * a1 - 1) + 4 * W;
                if (delta > 0 && is_square(delta) && delta % 2 == 1 || delta == 0) {
                    int t = sqrt(delta);
                    int q = (1 + t - 2 * a1) / 2;
                    if (q < 0) continue ;
                    //cout << len << ' ' << p << ' ' << q << '\n';
                    if (ans > len + p + q) {
                        ans = len + p + q;
                        reslen = len, resp = p, resq = q;
                    }
                }
            }
        }
        if (ans == 1e9) cout << "Impossible\n";
        else {
            for (int i = 1; i <= resp; ++i) cout << '0';
            for (int i = 1; i <= reslen; ++i) cout << '1';
            for (int i = 1; i <= resq; ++i) cout << '0';
            cout << '\n';
        }
    }
}

signed main () {
    ios::sync_with_stdio(false);
    freopen ("string.in", "r", stdin);
    freopen ("string.out", "w", stdout);
    cin >> C >> _;
    while (_--) solve();
    return 0;
}
