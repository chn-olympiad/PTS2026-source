#include <bits/stdc++.h>
using namespace std;
constexpr int N = 205;
int ID, T, n, k;
char s[N];
namespace A {
    char t[20];
    inline void solve() {
        while (T--) {
            cin >> n >> k;
            for (int i = 0; i < n; i++) cin >> s[i];
            s[n] = 1;
            bool R = 0;
            for (int len = n; len <= 15; len++) {
                for (int sta = 0; sta < (1 << len); sta++) {
                    for (int i = 0; i < len; i++)
                        t[i] = (sta >> i & 1) ^ 48;
                    bool F = 0;
                    for (int i = 0; i <= len - n; i++) {
                        bool f = 1;
                        for (int j = i; j < i + n; j++)
                            f &= !(t[j] ^ s[j - i]);
                        if (f) {
                            F = 1;
                            break;
                        }
                    }
                    if (!F) continue;
                    int cnt = 0;
                    for (int l = 0; l < len; l++) {
                        for (int r = l; r < len; r++) {
                            if (t[r] > s[r - l]) break;
                            if (t[r] < s[r - l]) {
                                cnt += len - r;
                                break;
                            }
                            if (r - l + 1 < n) cnt++;
                        }
                    }
                    if (cnt == k) {
                        for (int i = 0; i < len; i++)
                            cout << t[i];
                        cout << endl;
                        R = 1;
                        break;
                    }
                }
                if (R) break;
            }
            if (!R) cout << "Impossible" << endl;
        }
    }
}
namespace B {
    constexpr int N = 55;
    double dp[N][N];
    int num[N][N], lst[N][N];
    inline void output(int x) {
        while (x--) cout << '0';
    }
    inline void solve() {
        while (T--) {
            cin >> n >> k;
            for (int i = 0; i < n; i++) cin >> s[i];
            int M = (n - 1) * (n + 2) / 2;
            if (k < M) {
                cout << "Impossible" << endl;
                continue;
            }
            for (int i = 0; i <= n; i++)
                for (int j = 0; j <= n; j++)
                    dp[i][j] = 1e9;
            dp[0][M % (n - 1)] = n, num[0][M % (n - 1)] = M;
            int m = 0;
            for (int i = 1; i <= n - 1; i++) {
                m = i;
                int c = i * (i + 1) / 2;
                for (int j = 0; j < n - 1; j++) {
                    for (int l = 0; l < n; l++) {
                        int d = (j - l * c % (n - 1) + (n - 1)) % (n - 1);
                        if (dp[i][j] > dp[i - 1][d] + i * l + l - (l * c) * 1.0 / (n - 1)) {
                            dp[i][j] = dp[i - 1][d] + i * l + l - (l * c) * 1.0 / (n - 1);
                            num[i][j] = num[i - 1][d] + l * c;
                            lst[i][j] = d;
                        }
                    }
                }
            }
            int more = (k - num[m][k % (n - 1)]) / (n - 1);
            if (more < 0) {
                cout << "Impossible" << endl;
                continue;
            }
            output(n + more);
            int now = k % (n - 1);
            for (int i = m; i > 0; i--) {
                int c = i * (i + 1) / 2;
                int l = (num[i][now] - num[i - 1][lst[i][now]]) / c;
                for (int j = 1; j <= l; j++) {
                    cout << '1';
                    output(i);
                }
                now = lst[i][now];
            }
            cout << endl;
        }
    }
}
namespace C {
    inline void solve() {
    }
}
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> ID >> T;
    if (ID <= 3) A::solve();
    else if (ID <= 6) B::solve();
    else if (ID <= 9) C::solve();
}
