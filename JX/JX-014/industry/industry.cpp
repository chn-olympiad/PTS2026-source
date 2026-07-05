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

const int N = 1e5 + 5;
int c, n, m, pos, d[N];
vector<int> e[N];

namespace A {
    int F(int x, int y) {
        if (n == 2) return x == y ? 1 : 2;
        if (x == pos) return y == pos ? 1 : 2;
        return y == x ? 1 : (y == pos ? 2 : 3);
    }

    void solve() {
        scanf("%d", &m);
        while (m --) {
            int a[4], b[4], ox, oy, r, c1 = 1, c2 = 1;
            scanf("%d %d %d %d %d", &a[1], &b[1], &ox, &oy, &r);
            if (a[1] == b[1]) puts("1");
            else {
                if (ox) {
                    if (a[1] != pos) a[++ c1] = pos;
                    if (b[1] != pos) a[++ c1] = b[1];
                }
                if (oy) {
                    if (b[1] != pos) b[++ c2] = pos;
                    if (a[1] != pos) b[++ c2] = a[1];
                }
                int res = 0;
                for (int i = 1; i <= c1; i ++)
                    for (int j = 1; j <= c2; j ++)
                        res += (F(a[i], b[j]) <= r);
                write(res, 1);
            }
        }
    }
}

namespace B {
    int d[N], fa[N];

    void dfs(int u, int f) {
        fa[u] = f, d[u] = d[f] + 1;
        for (int i : e[u]) if (i != f) dfs(i, u);
    }

    int dis(int x, int y) {
        int res = 1;
        while (x != y) {
            if (d[x] < d[y]) y = fa[y], res ++;
            else x = fa[x], res ++;
        }
        return res;
    }

    void solve() {
        dfs(1, 0);
        scanf("%d", &m);
        while (m --) {
            int s, t, ox, oy, r;
            scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
            if (s == t || ox + oy == 1) puts("1");
            else if (ox && oy) write(dis(s, t), 1);
            else puts("0");
        }
    }
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    scanf("%d", &c);
    scanf("%d", &n);
    for (int i = 1; i < n; i ++) {
        int u, v; scanf("%d %d", &u, &v);
        e[u].pb(v), e[v].pb(u);
    }

    for (int i = 1; i <= n; i ++)
        if (e[i].size() == n - 1)
            pos = i;

    if (pos) A::solve();
    else B::solve();
    
    return 0;
}