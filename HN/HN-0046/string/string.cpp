#include<bits/stdc++.h>
using namespace std;
const int maxn = 105, maxk = 2005;
int sid, T, n, m, nid;
string s;
namespace Sub1 {
string ss[maxn];
int son[maxn][2], cnt;
int p1[maxn], p2[maxn];
int nxt[maxn][2];
int dp[505][maxn][maxk][2];
string ans;
int run(string s) {
    int u = 0;
    for (int i = 0; i < s.size(); i++) {
        int c = s[i] - '0';
        if (!son[u][c]) return u;
        u = son[u][c];
    }
    return u;
}
void ins(string s) {
    int u = 0;
    for (int i = 0; i < s.size(); i++) {
        int c = s[i] - '0';
        if (!son[u][c]) ss[son[u][c] = ++cnt] = ss[u] + s[i];
        u = son[u][c];
    }
}
void build(string s) {
    for (int i = 0; i <= cnt; i++) son[i][0] = son[i][1] = p1[i] = p2[i] = 0;
    cnt = 0;
    int u = 0;
    for (int i = 1; i <= n; i++) {
        int c = s[i] - '0';
        if (c == 1) {
            if (!son[u][0]) son[u][0] = ++cnt;
            p2[son[u][0]] = i;
            ss[son[u][0]] = ss[u] + "0";
        }
        if (!son[u][c]) son[u][c] = ++cnt;
        u = son[u][c]; ss[u] = s.substr(1, i);
        if (i != n) p1[u]++;
        else nid = u;
    }
    for (int i = 2; i <= n; i++) ins(s.substr(i, n - i + 1));
    for (int i = 2; i <= n; i++)
        for (int j = i; j <= n; j++)
            if (s[j] == '1') {
                string t = s.substr(i, j - i + 1);
                t[j - i] = '0';
                ins(t);
            }
    for (int i = 0; i <= cnt; i++) {
        if (son[i][0]) p1[son[i][0]] += p1[i];
        if (son[i][0] && p2[i]) p2[son[i][0]] = p2[i];
        if (son[i][1]) p1[son[i][1]] += p1[i];
        if (son[i][1] && p2[i]) p2[son[i][1]] = p2[i];
    }
    for (int i = 0; i <= cnt; i++) {
        nxt[i][0] = run("0" + ss[i]);
        nxt[i][1] = run("1" + ss[i]);
    }
    cerr << cnt << endl;
    // for (int i = 0; i <= cnt; i++) cout << ss[i] << ":::" << ss[nxt[i][0]] << ' ' << ss[nxt[i][1]] << endl;
}
void print(int i, int j, int k, int p) {
    if (i == 0) return;
    int nj = dp[i][j][k][p] / 4, np = (dp[i][j][k][p]) / 2 % 2, nk = k, q = dp[i][j][k][p] % 2;
    nk -= p1[j];
    if (p2[j]) nk -= i - p2[j] + 1;
    ans += (char)(dp[i][j][k][p] % 2 + '0');
    print(i - 1, nj, nk, np);
}
int calc(string ans) {
    int res = 0;
    for (int i = 0; i < ans.size(); i++) {
        for (int j = i; j < ans.size(); j++) {
            string t = " " + ans.substr(i, j - i + 1);
            res += (t < s);
        }
    }
    // cerr << ans << ' ' << res << endl;
    return res;
}
void work() {
    cin >> n >> m >> s; s = " " + s; ans = "";
    build(s);
    for (int j = 0; j <= cnt; j++)
        for (int k = 0; k <= m; k++)
            for (int p = 0; p <= 1; p++)
                dp[0][j][k][p] = -1;
    dp[0][0][0][0] = 0;
    for (int i = 1; i <= 500; i++) {
        // int x = (i & 1);
        for (int j = 0; j <= cnt; j++)
            for (int k = 0; k <= m; k++)
                for (int p = 0; p <= 1; p++)
                    dp[i][j][k][p] = -1;
        for (int j = 0; j <= cnt; j++)
            for (int k = 0; k <= m; k++)
                for (int p = 0; p <= 1; p++) {
                    if (dp[i - 1][j][k][p] == -1) continue;
                    for (int q = 0; q <= 1; q++) {
                        int nj = nxt[j][q], nk = k, np = p;
                        nk += p1[nj];
                        if (p2[nj]) nk += i - p2[nj] + 1;
                        if (nj == nid) np = 1;
                        if (nk <= m) dp[i][nj][nk][np] = j * 4 + p * 2 + q;
                    }
                }
        for (int j = 0; j <= cnt; j++)
            if (dp[i][j][m][1] != -1) {
                print(i, j, m, 1);
                // assert(calc(ans) == m);
                cout << ans << '\n';
                return;
            }
    }
    cout << "Impossible" << '\n';
}
}
namespace Sub2 {
string ss[2105];
int son[2105][2], cnt;
int p1[2105], p2[2105];
int nxt[2105][2];
int dp[105][2105][505][2];
string ans;
int run(string s) {
    int u = 0;
    for (int i = 0; i < s.size(); i++) {
        int c = s[i] - '0';
        if (!son[u][c]) return u;
        u = son[u][c];
    }
    return u;
}
void ins(string s) {
    int u = 0;
    for (int i = 0; i < s.size(); i++) {
        int c = s[i] - '0';
        if (!son[u][c]) ss[son[u][c] = ++cnt] = ss[u] + s[i];
        u = son[u][c];
    }
}
void build(string s) {
    for (int i = 0; i <= cnt; i++) son[i][0] = son[i][1] = p1[i] = p2[i] = 0;
    cnt = 0;
    int u = 0;
    for (int i = 1; i <= n; i++) {
        int c = s[i] - '0';
        if (c == 1) {
            if (!son[u][0]) son[u][0] = ++cnt;
            p2[son[u][0]] = i;
            ss[son[u][0]] = ss[u] + "0";
        }
        if (!son[u][c]) son[u][c] = ++cnt;
        u = son[u][c]; ss[u] = s.substr(1, i);
        if (i != n) p1[u]++;
        else nid = u;
    }
    for (int i = 2; i <= n; i++) ins(s.substr(i, n - i + 1));
    for (int i = 2; i <= n; i++)
        for (int j = i; j <= n; j++)
            if (s[j] == '1') {
                string t = s.substr(i, j - i + 1);
                t[j - i] = '0';
                ins(t);
            }
    for (int i = 0; i <= cnt; i++) {
        if (son[i][0]) p1[son[i][0]] += p1[i];
        if (son[i][0] && p2[i]) p2[son[i][0]] = p2[i];
        if (son[i][1]) p1[son[i][1]] += p1[i];
        if (son[i][1] && p2[i]) p2[son[i][1]] = p2[i];
    }
    for (int i = 0; i <= cnt; i++) {
        nxt[i][0] = run("0" + ss[i]);
        nxt[i][1] = run("1" + ss[i]);
    }
    cerr << cnt << endl;
    // for (int i = 0; i <= cnt; i++) cout << ss[i] << ":::" << ss[nxt[i][0]] << ' ' << ss[nxt[i][1]] << endl;
}
void print(int i, int j, int k, int p) {
    if (i == 0) return;
    int nj = dp[i][j][k][p] / 4, np = (dp[i][j][k][p]) / 2 % 2, nk = k, q = dp[i][j][k][p] % 2;
    nk -= p1[j];
    if (p2[j]) nk -= i - p2[j] + 1;
    ans += (char)(dp[i][j][k][p] % 2 + '0');
    print(i - 1, nj, nk, np);
}
int calc(string ans) {
    int res = 0;
    for (int i = 0; i < ans.size(); i++) {
        for (int j = i; j < ans.size(); j++) {
            string t = " " + ans.substr(i, j - i + 1);
            res += (t < s);
        }
    }
    // cerr << ans << ' ' << res << endl;
    return res;
}
void work() {
    cin >> n >> m >> s; s = " " + s; ans = "";
    build(s);
    for (int j = 0; j <= cnt; j++)
        for (int k = 0; k <= m; k++)
            for (int p = 0; p <= 1; p++)
                dp[0][j][k][p] = -1;
    dp[0][0][0][0] = 0;
    for (int i = 1; i <= 100; i++) {
        // int x = (i & 1);
        for (int j = 0; j <= cnt; j++)
            for (int k = 0; k <= m; k++)
                for (int p = 0; p <= 1; p++)
                    dp[i][j][k][p] = -1;
        for (int j = 0; j <= cnt; j++)
            for (int k = 0; k <= m; k++)
                for (int p = 0; p <= 1; p++) {
                    if (dp[i - 1][j][k][p] == -1) continue;
                    for (int q = 0; q <= 1; q++) {
                        int nj = nxt[j][q], nk = k, np = p;
                        nk += p1[nj];
                        if (p2[nj]) nk += i - p2[nj] + 1;
                        if (nj == nid) np = 1;
                        if (nk <= m) dp[i][nj][nk][np] = j * 4 + p * 2 + q;
                    }
                }
        for (int j = 0; j <= cnt; j++)
            if (dp[i][j][m][1] != -1) {
                print(i, j, m, 1);
                assert(calc(ans) == m);
                cout << ans << '\n';
                return;
            }
    }
    cout << "Impossible" << '\n';
}
}
void work() {
    if (sid >= 4 && sid <= 9) {Sub1::work(); return;}
    Sub2::work();
}
signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> sid >> T;
    while (T--) work();
    // cerr << (sizeof(Sub1::dp) + sizeof(Sub1::p1) + sizeof(Sub1::p2) + sizeof(Sub1::son) + sizeof(Sub1::ss)  + sizeof(Sub1::nxt)) * 1. / 1024 / 1024 << endl;
    // cerr << (sizeof(Sub2::dp) + sizeof(Sub2::p1) + sizeof(Sub2::p2) + sizeof(Sub2::son) + sizeof(Sub2::ss)  + sizeof(Sub2::nxt)) * 1. / 1024 / 1024 << endl;
    return 0;
}