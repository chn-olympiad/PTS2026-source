#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
namespace Sub1 {
    int n, k, s;
    void solve() {
        string t;
        cin >> n >> k >> t;
        s = 0;
        for (int i = 0; i < n; i++) {
            s = s * 2 + t[i] - '0';
        }
        int mn = 20, ans = -1;
        for (int i = 0; i < (1 << 15); i++) {
            int len = 0, t = i;
            while (t) {
                len++;
                t >>= 1;
            }
            bool flg = 0;
            int cnt = 0;
            for (int l = 0; l < len; l++) {
                for (int r = l; r < len; r++) {
                    if (r - l + 1 == n && ((i >> l) & ((1 << n) - 1)) == s) {
                        flg = true;
                    }
                    int pi = ((i >> l) & ((1 << (r - l + 1)) - 1)), ps = s;
                    if (r - l + 1 < n) {
                        pi <<= (n - (r - l + 1));
                    } else {
                        ps <<= (r - l + 1 - n);
                    }
                    if (pi < ps || (pi == ps && r - l + 1 < n)) {
                        cnt++;
                    }
                }
            }
            for (int j = 0; j <= 15 - len; j++) {
                if (flg && cnt == k) {
                    if (len + j < mn) {
                        mn = len + j;
                        ans = i;
                    }
                }
                if (cnt > k) {
                    continue;
                }
                for (int r = 0; r < len; r++) {
                    if (r + j + 2 == n && (i >> (len - r - 1)) == s) {
                        flg = true;
                    }
                    int pi = i >> (len - r - 1), ps = s;
                    if (r + j + 2 < n) {
                        pi <<= (n - (r + j + 2));
                    } else {
                        ps <<= (r + j + 2 - n);
                    }
                    if (pi < ps || (pi == ps && r + j + 2 < n)) {
                        cnt++;
                    }
                }
                if (s > 0) {
                    cnt += j + 1;
                } else {
                    cnt += min(j + 1, n - 1);
                }
            }
        }
        if (ans == -1) {
            cout << "Impossible\n";
        } else {
            string s;
            while (ans) {
                s += (ans & 1) + '0';
                ans >>= 1;
            }
            while ((int)s.size() < mn) {
                s += '0';
            }
            reverse(s.begin(), s.end());
            cout << s << '\n';
        }
    }
};
namespace Sub2 {
    const int MAXK = 2005, INF = 1e9;
    int n, k;
    string s;
    int dp[MAXK], frm[MAXK];
    ll calc(ll x) {
        if (x < n - 2) {
            return x * (x + 1) / 2;
        } else {
            return (n - 1) * (x + 1) - (ll)n * (n - 1) / 2;
        }
    }
    void solve() {
        cin >> n >> k >> s;
        for (int i = 0; i <= k; i++) {
            dp[i] = INF;
        }
        dp[0] = 0;
        for (int i = 1; i <= k; i++) {
            for (int j = 1; ; j++) {
                ll cur = calc(j);
                if (cur > i) {
                    break;
                }
                if ((ll)dp[i - cur] + j + 1 < dp[i]) {
                    dp[i] = dp[i - cur] + j + 1;
                    frm[i] = j;
                }
            }
        }
        int ans = INF, len = 0;
        for (int i = n; ; i++) {
            ll cur = calc(i);
            if (cur > k) {
                break;
            }
            if (dp[k - cur] + i < ans) {
                ans = dp[k - cur] + i;
                len = i;
            }
        }
        if (ans == INF) {
            cout << "Impossible\n";
        } else {
            string s;
            for (int i = 1; i <= len; i++) {
                s += '0';
            }
            int pos = k - calc(len);
            while (pos != 0) {
                s += '1';
                for (int i = 1; i <= frm[pos]; i++) {
                    s += '0';
                }
                pos -= calc(frm[pos]);
            }
            cout << s << '\n';
        }
    }
};
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int c, t;
    cin >> c >> t;
    if (1 <= c && c <= 3) {
        while (t--) {
            Sub1::solve();
        }
    } else if (c == 0 || (4 <= c && c <= 6)) {
        while (t--) {
            Sub2::solve();
        }
    }
    return 0;
}