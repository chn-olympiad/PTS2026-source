#include <cstdio>
#include <vector>
#include <algorithm>
#include <functional>

constexpr int MAX_N = 100000 + 2;
constexpr int MAX_n = 2000 + 2;

int c, n, m, *cur;
int h[MAX_n], pa[MAX_n], rnk[MAX_n][MAX_n], buc[MAX_n];

std::vector<int> G[MAX_N], vec[MAX_n], a[MAX_n];

namespace case1 {

int x;

int f(int a, int b) {
    if (a == b) {
        return 1;
    }

    if (a == x) {
        return 2;
    }

    if (n > 2 && G[b].size() == 1) {
        return 3;
    }

    return 2;
}

void solve() {
    for (int i = 1; i <= n; i++) {
        if (G[i].size() == n - 1) {
            x = i;
            break;
        }
    }

    while (m--) {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);

        std::vector<int> path = {s};

        if (s != t) {
            path.push_back(t);
        }

        if (s != x && t != x) {
            path.push_back(x);
        }

        int ans = 0;

        for (int a : (ox ? path : std::vector<int>(1, s))) {
            for (int b : (oy ? path : std::vector<int>(1, t))) {
                ans += f(a, b) <= r;
            }
        }

        printf("%d\n", ans);
    }
}

}

namespace case2 {

constexpr int MAX_LOG_N = 17 + 2;

int d[MAX_N], st[MAX_LOG_N][MAX_N], pre[MAX_N];

int less(int x, int y) {
    return pre[x] < pre[y] ? x : y;
}

int LCA(int x, int y) {
    if (x == y) {
        return x;
    }

    if ((x = pre[x]) > (y = pre[y])) {
        std::swap(x, y);
    }

    int p = std::__lg(y - x);

    return less(st[p][x], st[p][y - (1 << p)]);
}

int dis(int x, int y) {
    return d[x] + d[y] - d[LCA(x, y)] * 2;
}
 
void DFS(int u, int fa) {
    static int t = 0;

    st[0][t] = fa;
    pre[u] = ++t;
    d[u] = d[fa] + 1;

    for (int v : G[u]) {
        if (v != fa) {
            DFS(v, u);
        }
    }
}

void init() {
    DFS(1, 0);

    for (int i = 1; i <= std::__lg(n); i++) {
        for (int j = 1; j + (1 << i) <= n; j++) {
            st[i][j] = less(st[i - 1][j],
              st[i - 1][j + (1 << (i - 1))]);
        }
    }
}

void solve() {
    init();

    while (m--) {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);

        if (!(ox || oy)) {
            printf("%d\n", s == t);
        } else {
            printf("%d\n", ox && oy ? dis(s, t) + 1 : 1);
        }

    }
}

}

void DFS(int u, int fa) {
    pa[u] = fa;
    h[u] = 0;

    for (int v : G[u]) {
        if (v != fa) {
            DFS(v, u);
            h[u] = std::max(h[u], h[v]);
        }
    }

    vec[++h[u]].push_back(u);
}

void calc(int u, int fa, int rt) {
    if (u != rt) {
        a[rt].push_back(cur[u]);
    }

    for (int v : G[u]) {
        if (v != fa) {
            calc(v, u, rt);
        }
    }
}

void solve(int x) {
    for (int i = 1; i <= n; i++) {
        vec[i].clear();
        buc[i] = 0;
    }

    DFS(x, 0);

    cur = rnk[x];

    int cnt = 0;

    for (int i = 1; i <= h[x]; i++) {
        for (int u : vec[i]) {
            a[u].clear();
            calc(u, pa[u], u);

            std::stable_sort(a[u].begin(),
              a[u].end(), std::greater<int>());
        }

        std::stable_sort(vec[i].begin(), vec[i].end(), [](int i, int j) {
            return a[i] < a[j];
        });

        cur[vec[i][0]] = ++cnt;

        for (int j = 1; j < vec[i].size(); j++) {
            if (a[vec[i][j]] != a[vec[i][j - 1]]) {
                cnt++;
            }

            cur[vec[i][j]] = cnt;
        }
    }

    for (int i = 1; i <= n; i++) {
        buc[cur[i]]++;
    }

    for (int i = n; i; i--) {
        buc[i] += buc[i + 1];
    }

    for (int i = 1; i <= n; i++) {
        cur[i] = buc[cur[i] + 1] + 1;
    }
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    scanf("%d%d", &c, &n);

    for (int i = 1, u, v; i < n; i++) {
        scanf("%d%d", &u, &v);

        G[u].push_back(v);
        G[v].push_back(u);
    }

    scanf("%d", &m);

    if (c == 1) {
        return case1::solve(), 0;
    }

    if (c == 2) {
        return case2::solve(), 0;
    }

    for (int x = 1; x <= n; x++) {
        solve(x);
    }

    while (m--) {
        int s, t, r;
        scanf("%d%d%*d%*d%d", &s, &t, &r);

        printf("%d\n", rnk[s][t] <= r);
    }

    return 0;
}
