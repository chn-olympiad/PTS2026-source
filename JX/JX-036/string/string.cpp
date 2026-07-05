#include <bits/stdc++.h>
using namespace std;

int n, k;
string s;

namespace Sub1 {

void work() {
    cin >> n >> k >> s;
    // cerr << n << " " << k << " " << s << endl;
    for (int len = s.size(); len <= 16; len++) {
        // cerr << len << endl;
        for (int mask = 0; mask < (1 << len); mask++) {
            string t = "";
            for (int i = 0; i < len; i++) t += char('0' + (mask >> i & 1));
            bool flag = false;
            int cnt = 0;
            for (int l = 0; l < len; l++) for (int r = l; r < len; r++) {
                string cur = t.substr(l, r - l + 1);
                if (cur == s) flag = true;
                else if (cur < s) {
                    cnt++;
                }
            }
            if (flag && cnt == k) {
                cout << t << endl;
                return;
            }
        }
    }
    cout << "Impossible" << endl;
}

}

namespace Sub2 {

constexpr int MAXK = 2005;
constexpr int MAXN = 55;
bool f[1005][MAXK][MAXN][2];

void work() {
    cin >> n >> k >> s;
    memset(f, 0, sizeof f);
    int m = n - 1;
    f[0][0][0][0] = true;
    int p = -1, last, rest, stat;
    for (int i = 1; i <= 1000; i++) {
        for (int j = 1; j <= m; j++) {
            for (int t = 0; t <= k; t++) {
                f[i][j][t][0] |= f[i - 1][j - 1][t - j][0];
                f[i][j][t][1] |= f[i - 1][j - 1][t - j][1];
            }
        }
        for (int t = 0; t <= k; t++) {
            f[i][m][t][1] |= f[i - 1][m][t - m][0];
            f[i][m][t][0] |= f[i - 1][m][t - m][0];
            f[i][m][t][1] |= f[i - 1][m][t - m][1];
            for (int j = 1; j <= m; j++) {
                f[i][0][t][0] |= f[i - 1][j][t][0];
                f[i][0][t][1] |= f[i - 1][j][t][1];
            }
        }
        for (int j = 0; j <= m; j++) {
            if (f[i][j][k][1]) {
                p = i;
                last = j;
                rest = k;
                stat = 1;
                break;
            }
        }
        if (p != -1) break;
    }

    if (p == -1) {
        cout << "Impossible" << endl;
        return;
    }
    // cerr << p << endl;

    string ans = "";
    // assert(f[p][last][rest][stat]);
    for (int i = p; i > 0; i--) {
        if (f[i - 1][last - 1][rest - last][stat]) {
            rest -= last;
            last--;
            ans += '0';
            continue;
        }
        if (last == m && f[i - 1][last][rest - m][stat]) {
            rest -= m;
            ans += '0';
            continue;
        }
        if (last == m && stat == 1 && f[i - 1][last][rest - m][0]) {
            rest -= m;
            stat = 0;
            ans += '0';
            continue;
        }
        if (last == 0) {
            for (int j = 1; j <= m; j++) if (f[i - 1][j][rest][stat]) {
                last = j;
                ans += '1';
                break;
            }
        }
    }
    reverse(ans.begin(), ans.end());
    cout << ans << endl;
}

}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int c, t;
    cin >> c >> t;
    while (t--) {
        if (c <= 3) Sub1::work();
        else if (c <= 6) Sub2::work();
    }

    return 0;
}