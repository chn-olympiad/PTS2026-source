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

const int N = 1e3 + 5;
int c, n, m, a[N], b[N], op[N], ans[N];

void solve() {
    int tot = 0;
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i ++)
        scanf("%d", &a[i]), tot ^= a[i];
    for (int i = 1; i <= m; i ++)
        scanf("%d", &b[i]), tot ^= b[i];

    if (tot) { puts("No"); return ; }

    if (n == m) {
        for (int i = 1; i <= n; i ++) {
            if (a[i] != b[i]) {
                puts("No"); return ;
            }
        }
        puts("Yes\n"); return ;
    }

    if (m == 1) {
        puts("Yes");
        for (int i = 1; i <= n - m; i ++)
            write(1, i == n - m);
        return ;
    }
    
    if (n <= 16) {
        int t = n - m;
        for (int i = 0; i < (1 << t); i ++) {
            int l = n + 1, r = 2 * n;
            copy(a + 1, a + 1 + n, op + l);
            for (int j = 0; j < t; j ++) {
                if ((i >> j) & 1) op[++ r] = op[l] ^ op[l + 1], l += 2;
                else op[-- l] = op[r] ^ op[r - 1], r -= 2;
            }
            bool flag = 1;
            for (int j = l; j <= r; j ++)
                flag &= op[j] == b[j - l + 1];
            if (flag) {
                puts("Yes");
                for (int j = 0; j < t; j ++)
                    write(2 - ((i >> j) & 1), j == t - 1);
                return ;
            }
        }
        puts("No"); return ;
    }

    if (m == 2) {
        for (int i = 1; i <= n; i ++) {
            int s = 0;
            for (int j = i; j <= n; j ++) {
                s ^= a[j];
                if (s == b[1] || s == b[2]) {
                    puts("Yes");
                    for (int t = 1; t <= n - m; t ++)
                        write(1, t == n - m);
                    return ;
                }
            }
        }
        puts("No"); return ;
    }

    if (m == 3) {
        puts("Yes");
        int l = n + 1, r = 2 * n;
        copy(a + 1, a + 1 + n, op + l);
        while (r - l >= 3) {
            if ((op[l] & 1) + (op[l + 1] & 1) <= 1) {
                write(1, r - l == 3);
                op[++ r] = op[l] ^ op[l + 1], l += 2;
            } else {
                write(2, r - l == 3);
                op[-- l] = op[r] ^ op[r - 1], r -= 2;
            }
        }
        return ;
    }

    if ((n - m) % 3) { puts("No"); return ; }

    int x = 4, y = 3, s = 0;
    bool flag = 1;

    for (int i = 4; i < m; i ++) {
        while (true) {
            if (y == n) { puts("No"); return ; }
            s ^= a[++ y];
            if (s == b[i] && (y - x) % 3 == 0 && (y != x || flag)) {
                ans[i] = y - x + 1;
                flag |= (x != y);
                x = y + 1, s = 0;
                break;
            }
        }
    }
    
    if (x == n) { puts("No"); return ; }
    ans[m] = n - x + 1;

    puts("Yes"); int cnt = 0;

    for (int i = m; i >= 4; i --) {
        if (ans[i] == 1) break;
        cnt ++;
        for (int j = 1; j <= ans[i] / 3; j ++) {
            write(2, 0), write(2, 0);
            if (j != ans[i] / 3) write(1, 0);
        }
    }

    for (int i = 1; i <= cnt; i ++)
        write(1, 0);

    puts("");
}

signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    int t; scanf("%d %d", &c, &t);
    while (t --) solve();
    
    return 0;
}