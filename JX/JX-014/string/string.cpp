#include <bits/stdc++.h>
#define ull unsigned long long
#define pii pair<int, int>
#define ll long long
#define pb push_back
#define fir first
#define sec second
using namespace std;

template<typename T> inline void write(T x, int f = -1) {
    if (x < 0) putchar('-'), x = -x;
    static short Stack[50], top(0);
    do Stack[++ top] = x % 10, x /= 10; while (x);
    while (top) putchar(Stack[top --] | 48);
    if (~ f) putchar(f ? '\n' : ' ');
}

const int N = 3e3 + 5;
int c, n, k, a[N];

namespace A {
    int b[N];

    void solve() {
        for (int m = n; m <= 15; m ++) {
            for (int v = 0; v < (1 << m); v ++) {
                for (int i = 1; i <= m; i ++)
                    b[i] = (v >> (i - 1)) & 1;
                int tot = 0; bool flag = 0;
                for (int l = 1; l <= m; l ++) {
                    int status = 0, cnt = 0;
                    for (int r = l; r <= m; r ++) {
                        ++ cnt;
                        if (! status) {
                            if (b[r] < a[cnt]) status = 1;
                            else if (b[r] > a[cnt]) status = 2;
                            else if (cnt == n) flag = 1, status = 2;
                        }
                        tot += (status <= 1);
                    }
                }
                if (tot == k && flag) {
                    for (int i = 1; i <= m; i ++)
                        write(b[i], i == m ? 1 : -1);
                    return ;
                }
            }
        }

        puts("Impossible");
    }
}

namespace B {
    int len, ans[N], val[N], dp[N], from[N];

    void solve() {
        if (n == 1 || n * (n + 1) / 2 - 1 > k) puts("Impossible");
        else {
            for (int i = 1; ; i ++) {
                val[i] = val[i - 1] + min(i, n - 1);
                if (val[i] == k) {
                    for (int j = 1; j <= i; j ++)
                        write(0, j == i ? 1 : -1);
                    return ;
                }
                if (val[i] > k) break;
            }

            dp[0] = 0;
            for (int i = 1; i <= k; i ++) {
                dp[i] = 1e9;
                for (int j = 1; val[j] <= i; j ++) {
                    int num = dp[i - val[j]] + j + 1;
                    if (num < dp[i]) dp[i] = num, from[i] = j;
                }
            }

            len = 1e9;
            for (int i = n; val[i] <= k; i ++) {
                int rem = k - val[i];
                if (i + dp[rem] < len) {
                    len = i + dp[rem];
                    fill(ans + 1, ans + 1 + i, 0);
                    int cnt = i, pos = rem;
                    while (pos) {
                        ans[++ cnt] = 1;
                        for (int j = 1; j <= from[pos]; j ++)
                            ans[++ cnt] = 0;
                        pos -= val[from[pos]];
                    }
                }
            }

            for (int i = 1; i <= len; i ++)
                write(ans[i], i == len ? 1 : -1);
        }
    }
}

namespace C {
    void solve() {
        if (n * (n + 1) / 2 - 1 > k) puts("Impossible");
        else {
            for (int m = n; ; m ++) {
                if (m * (m + 1) / 2 <= k) continue;
                int left = m * (m + 1) / 2 - k;
                int mx = m - n + 1;
                if (left <= mx) {
                    int pos = m - n - left + 2;
                    for (int i = 1; i < pos; i ++) write(0);
                    for (int i = pos; i < pos + n; i ++) write(1);
                    for (int i = pos + n; i <= m; i ++) write(0);
                    puts(""); return ;
                } else {
                    puts("Impossible");
                    return ;
                }
            }
        }
    }
}

void solve() {
    char s[N];
    scanf("%d %d", &n, &k);
    scanf("%s", s + 1);

    for (int i = 1; i <= n; i ++)
        a[i] = s[i] - '0';

    if (c <= 3) A::solve();
    else if (c <= 6) B::solve();
    else C::solve();
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    int t; scanf("%d %d", &c, &t);
    while (t --) solve();
    
    return 0;
}