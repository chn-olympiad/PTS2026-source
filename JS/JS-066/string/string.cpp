#include <bits/stdc++.h>
#define int long long
using namespace std;
bool Mbeg;
const int N(205);
int n, k; string s;
namespace A {
    void solve() {
        for (int len = 1; len <= 15; len++) {
            if (len * (len + 1) / 2 < k) continue;
            int up = 1 << len;
            for (int i = 0; i < up; i++) {
                int cnt = k;
                bool f = 0;
                for (int j = 0; cnt >= 0 && j < len; j++) {
                    for (int kk = j; cnt >= 0 && kk < len; kk++) {
                        if (((i >> kk) & 1) < s[kk-j]-'0') {
                            cnt -= len - kk;
                            break;
                        }
                        if (((i >> kk) & 1) > s[kk-j]-'0') {
                            break;
                        }
                        if (kk - j + 1 == s.size()) {
                            f = 1;
                            break;
                        }
                        cnt--;
                    }
                }
                if (f && cnt == 0) {
                    for (int j = 0; j < len; j++) {
                        cout << ((i >> j) & 1);
                    }
                    cout << '\n';
                    return;
                }
            }
        }
        cout << "Impossible\n";
    }
}
namespace B {
    int dp[4005][2], fr[4005], val[4005];
    void solve() {
        if (n == 1) {
            cout << "Impossible\n";
            return;
        }
        memset(dp, 0x3f, sizeof dp);
        dp[0][0] = -1;
        for (int i = 1; i <= 4000; i++) val[i] = val[i - 1] + min(i, n - 1);
        for (int i = 1; i <= 4000; i++) {
            bool now = i >= n;
            for (int j = val[i]; j <= 4000; j++) {
                if (dp[j - val[i]][0] + i + 1 < dp[j][now]) {
                    dp[j][now] = dp[j - val[i]][0] + i + 1;
                    fr[j] = i;
                }
                if (now && dp[j - val[i]][1] + i + 1 < dp[j][1]) {
                    dp[j][1] = dp[j - val[i]][1] + i + 1;
                    fr[j] = i;
                }
            }
        }
        if (dp[k][1] > 1e9) {
            cout << "Impossible\n";
            return;
        }
        int cur = k; bool bf = 0;
        while (cur) {
            int len = fr[cur];
            if (bf) cout << '1';
            for (int i = 1; i <= len; i++)cout << '0';
            cur -= val[len];
            bf = 1;
        }
        cout << '\n';
    }
}
namespace C {
    const int MAX = 4000;
    int dp[MAX+5][MAX+5], vis[MAX+5][MAX+5];
    bitset<MAX+5> dp2[MAX+5], vis2[MAX+5];
    int val[MAX+5];
    int fr[MAX+5][MAX+5][2];
    int fr2[MAX+5][MAX+5][2];
    void solve() {
        memset(dp, 0, sizeof dp);
        memset(vis, 0, sizeof vis);
        for (int i = 0; i <= MAX; i++) dp2[i] = vis2[i] = 0;
        for (int i = 1; i <= n - 1; i++) val[i] = val[i - 1] + i;
        memset(fr2, 0, sizeof fr2);
        dp[0][0] = 1;
        for (int i = 0; i <= MAX; i++) {
            for (int j = 0; j <= k; j++) {
                if (i >= 1 && j >= n && dp2[i - 1][j - n]) {
                    dp[i][j] = 2;
                    fr[i][j][0] = fr[i - 1][j - n][0];
                    fr[i][j][1] = fr[i - 1][j - n][1];
                }
                if (i >= 1 && j >= n - 1 && vis2[i - 1][j - (n - 1)]) {
                    vis[i][j] = 2;
                    fr2[i][j][0] = fr2[i - 1][j - n + 1][0];
                    fr2[i][j][1] = fr2[i - 1][j - n + 1][1];
                }
                if (!dp[i][j]) continue;
                for (int l = 0, ni = 0, nj = 0;
                    (ni = i + l + 1) <= MAX &&
                    (nj = j + i * l + val[l]) <= k &&
                    l <= n - 1;
                    l++) {
                    nj += ni;
                    if (dp[ni][nj] < dp[i][j]) {
                        dp[ni][nj] = dp[i][j];
                        fr[ni][nj][0] = i;
                        fr[ni][nj][1] = j;
                    }
                    if (l == n - 1) dp2[ni][nj] = 1;
                    nj -= ni;
                    if (vis[ni][nj] < vis[i][j]) {
                        vis[ni][nj] = vis[i][j];
                        fr2[ni][nj][0] = i;
                        fr2[ni][nj][1] = j;
                    }
                    if (l == n - 1) vis2[ni][nj] = 1;
                }
            }
        }
        int minl = 0;
        while (minl <= MAX && !dp[minl][k]) minl++;
        int I, J;
        if (minl <= MAX) {
            I = minl, J = k;
        } else {
            minl = 0;
            while (minl <= MAX && !vis[minl][k]) minl++;
            if (minl <= MAX) {
                I = fr2[minl][k][0], J = fr2[minl][k][1];
                cout << string(minl - I, '1');
            } else return cout << "Impossible\n", void();
        }
        while (I) {
            int fi = fr[I][J][0], fj = fr[I][J][1];
            cout << 0 << string(I - fi - 1, '1');
            I = fi, J = fj;
        }
        cout << '\n';
    }
}
void work(int kase, int tid) {
    cin >> n >> k >> s;
    if (1 <= kase && kase <= 3) return A::solve();
    if (4 <= kase && kase <= 6) return B::solve();
    if (7 <= kase && kase <= 9) return C::solve();
}
bool Med;
signed main() {
    cin.tie(0), cout.tie(0)->sync_with_stdio(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    clock_t cl = clock();
    for (int i = 1; i <= T; i++) work(c, i);
    cerr << (clock()-cl)*1.0/CLOCKS_PER_SEC << "s\n";
    cerr << (&Med-&Mbeg)*1.0/1024/1024 << " MB\n";
    return 0;
}
