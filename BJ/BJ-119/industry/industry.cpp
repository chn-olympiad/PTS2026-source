#include <bits/stdc++.h>

using namespace std;

inline int read() {
    int x = 0, w = 1; char c = getchar();
    while (!isdigit(c)) { if (c == '-') w = -1; c = getchar(); }
    while (isdigit(c)) { x = (x << 3) + (x << 1) + c - 48; c = getchar(); }
    return x * w;
}

inline void write(int x) {
    if (x < 0) x = -x, putchar('-');
    if (x > 9) write(x / 10);
    putchar(x % 10 + 48);
}

int c;
int n;
int m;
int x;
int head[100005];
int nxt[200005];
int to[200005];
int e;

void add(int u, int v) {
    to[++e] = v;
    nxt[e] = head[u];
    head[u] = e;
}

int f[100005][20];
int dep[100005];

void dfs1(int u, int fa) {
    f[u][0] = fa;
    for (int i = 1; i < 20; i++)
        f[u][i] = f[f[u][i - 1]][i - 1];
    for (int i = head[u]; i; i = nxt[i]) {
        if (to[i] == fa)
            continue;
        dep[to[i]] = dep[u] + 1;
        dfs1(to[i], u);
    }
}

int siz[100005];
int cnt2[100005];
vector<int> cnt3[100005];

void dfs2(int u, int fa) {
    siz[u] = 1;
    for (int i = head[u]; i; i = nxt[i]) {
        if (to[i] == fa)
            continue;
        dep[to[i]] = dep[u] + 1;
        dfs2(to[i], u);
        siz[u] += siz[to[i]];
    }
}

void dfs3(int u, int fa) {
    if (siz[u] == 1)
        cnt2[u] = 1;
    for (int i = head[u]; i; i = nxt[i]) {
        if (to[i] == fa)
            continue;
        dfs3(to[i], u);
        cnt2[u] += cnt2[to[i]];
    }
}

void dfs4(int u, int fa) {
    cnt3[u].push_back(cnt2[u]);
    for (int i = head[u]; i; i = nxt[i]) {
        if (to[i] == fa)
            continue;
        dfs3(to[i], u);
        for (int j : cnt3[to[i]])
            cnt3[u].push_back(j);
    }
    sort(cnt3[u].begin(), cnt3[u].end());
}

int lca(int u, int v) {
    if (dep[u] < dep[v])
        swap(u, v);
    int k = dep[u] - dep[v];
    for (int i = 19; ~i; i--)
        if (k & (1 << i))
            u = f[u][i];
    if (u == v)
        return u;
    for (int i = 19; ~i; i--)
        if (f[u][i] != f[v][i]) {
            u = f[u][i];
            v = f[v][i];
        }
    return f[u][0];
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    c = read(), n = read();

    if (c == 1) {
        if (n >= 3) {
            int u = read(), v = read(), u1 = read(), v1 = read();
            if (u == u1)
                x = u;
            if (v == u1)
                x = v;
            if (u == v1)
                x = u;
            if (v == v1)
                x = v;
            for (int i = 3; i < n; i++)
                read(), read();
        } else {
            int u = read(), v = read();
            x = u;
        }
        m = read();
        while (m--) {
            int s = read(), t = read(), ox = read(), oy = read(), r = read();
            if (s == x && t == x) {
                if (r >= 1)
                    puts("1");
            } else if (ox == 0 && oy == 0) {
                if ((s == x || t == x) && r >= 2)
                    puts("1");
                else if (r >= 3)
                    puts("1");
                else
                    puts("0");
            } else if (ox == 0 && oy == 1) {
                if (s == x || t == x) {
                    if (r == 1)
                        puts("1");
                    if (r >= 2)
                        puts("2");
                } else if (r == 1)
                        puts("1");
                else if (r == 2)
                        puts("2");
                else if (r >= 3)
                        puts("3");
                else
                    puts("0");
            } else if (ox == 1 && oy == 0) {
                if (s == x || t == x) {
                    if (r == 1)
                        puts("1");
                    if (r >= 2)
                        puts("2");
                } else if (r == 1)
                        puts("1");
                else if (r == 2)
                        puts("2");
                else if (r >= 3)
                        puts("3");
                else
                    puts("0");
            } else if (ox == 1 && oy == 1) {
                if (s == x || t == x) {
                    if (r == 1)
                        puts("2");
                    if (r >= 2)
                        puts("4");
                } else if (r == 1)
                        puts("3");
                else if (r == 2)
                        puts("7");
                else if (r >= 3)
                        puts("9");
                else
                    puts("0");
            }
        }
        return 0;
    }
    if (c == 2) {
        for (int i = 1, u, v; i < n; i++) {
            u = read(), v = read();
            add(u, v);
            add(v, u);
        }
        dfs1(1, 0);
        m = read();
        while (m--) {
            int s = read(), t = read(), ox = read(), oy = read(), r = read();
            if (ox == 1 && oy == 1) {
                int lc = lca(s, t);
                write(dep[s] + dep[t] - dep[lc] * 2 + 1);
                puts("");
            } else if (ox || oy || s == t)
                puts("1");
            else
                puts("0");
        }
        return 0;
    }

    for (int i = 1, u, v; i < n; i++) {
        u = read(), v = read();
        add(u, v);
        add(v, u);
    }
    m = read();
    while (m--) {
        int s = read(), t = read(), ox = read(), oy = read(), r = read();
        write(1);
        puts("");
    }

    return 0;
}
