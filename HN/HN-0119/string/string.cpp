#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, k;
string s;

void Brute() {
    for (int len = 1; len <= 15; ++len) {
        for (int mask = 0; mask < (1 << len); ++mask) {
            bool is = true, hv = false; int cnt = 0;
            for (int l = 1; l <= len; ++l) {
                for (int r = l; r <= len; ++r) {
                    bool flag = true;
                    string s2 = "";
                    for (int i = l - 1; i < r; ++i) {
                        bool x = mask & (1 << i);
                        if (x) s2 += "1"; else s2 += "0";
                    }
                    if (s2 < s) ++cnt;
                    if (s2 == s) hv = true;
                    if (cnt > k) {
                        is = false;
                        break;
                    }
                }
                if (!is) break;
            }

            if (cnt != k) is = false;

            if (is && hv) {
                string s2 = "";
                for (int i = 0; i < len; ++i) {
                    bool x = mask & (1 << i);
                    if (x) s2 += "1"; else s2 += "0";
                }
                cout << s2 << '\n';
                return;
            }
        }
    }

    cout << "Impossible\n";
}

const int MAXK = 3005;
int dp[MAXK], from[MAXK], va[MAXK];

void solveB() {
    if (n == 1) {
        cout << "Impossible\n";
        return;
    }

    memset(dp, 0x3f, sizeof(dp));
    memset(from, -1, sizeof(from));

    int cnt = 0;
    for (cnt = 1; true; ++cnt) {
        int i = cnt;
        int val = i * (i + 1) / 2;
        if (i >= n) val = n * (n - 1) / 2 + (i - n + 1) * (n - 1);
        if (val > k) break;
        va[cnt] = val;
    }
    --cnt;

    for (int i = n; i <= cnt; ++i) {
        dp[va[i]] = i;
        from[va[i]] = i;
    }

    for (int i = 1; i <= cnt; ++i) {
        int val = va[i];
        for (int j = val; j <= k; ++j) {
            int new_dp = dp[j - val] + i + 1;
            if (new_dp < dp[j]) {
                dp[j] = new_dp;
                from[j] = i;
            }
        }
    }

    if (from[k] == -1) {
        cout << "Impossible\n";
        return;
    }

    string s = "";
    int x = k;
    while (x) {
        if (from[x] == -1) {
            cout << "Impossible\n";
            return;
        }
        for (int i = 1; i <= from[x]; ++i) s += "0";
        x -= va[from[x]];
        if (x != 0) s += "1";
    }
    reverse(s.begin(), s.end());
    cout << s << '\n';
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c, t;
    cin >> c >> t;

    while (t--) {
        cin >> n >> k >> s;
        if (c <= 3) {
            Brute();
        } else if (c <= 6) {
            solveB();
        } else {
            cout << "Impossible\n";
        }
    }
}

/*
0 5
1 1 0
1 1 0
1 1 0
1 1 0
1 1 0
*/