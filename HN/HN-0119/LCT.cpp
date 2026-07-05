#include <bits/stdc++.h>
#define int long long
#define ls(p) ch[p][0]
#define rs(p) ch[p][1]
using namespace std;

const int MAXN = 1e5 + 100;
int ch[MAXN][2], fa[MAXN], sum[MAXN], val[MAXN], n;
bool tag[MAXN];

bool dir(int x) {
    return rs(fa[x]) == x;
}

bool isroot(int x) {
    return ls(fa[x]) != x && rs(fa[x]) != x;
}

void pushup(int u) {
    sum[u] = val[u] ^ sum[ls(u)] ^ sum[rs(u)];
}

void maketag(int x) {
    tag[x] ^= 1;
    swap(ls(x), rs(x));
}

void pushdown(int u) {
    if (tag[u]) {
        if (ls(u)) maketag(ls(u));
        if (rs(u)) maketag(rs(u));
        tag[u] = false;
    }
}

void update(int u) {
    if (!isroot(u)) {
        update(fa[u]);
    }
    pushdown(u);
}

void rotate(int x) {
    int y = fa[x], z = fa[y], r = dir(x), t = ch[x][!r];
    if (!isroot(y)) ch[z][dir(y)] = x;
    ch[x][!r] = y, ch[y][r] = t;
    fa[y] = x, fa[x] = z;
    if (t) fa[t] = y;
    pushup(y), pushup(x);
}

void splay(int x) {
    update(x);
    for (int f = fa[x]; !isroot(x); rotate(x), f = fa[x]) {
        if (!isroot(f)) {
            rotate(dir(f) == dir(x) ? f : x);
        }
    }
}

void access(int x) {
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);
        rs(x) = y;
        pushup(x);
    }
}

void makeroot(int x) {
    access(x);
    splay(x);
    maketag(x);
}

int findroot(int x) {
    access(x);
    splay(x);
    while (ls(x)) x = ls(x);
    splay(x);
    return x;
}

void link(int x, int y) {
    if (findroot(x) != findroot(y)) {
        makeroot(x);
        fa[x] = y;
    }
}

void cut(int x, int y) {
    makeroot(x);
    if (findroot(y) != x || ls(x) != y || ls(y)) return;
    ls(x) = fa[y] = 0;
}

void split(int x, int y) {
    makeroot(x);
    access(y);
    splay(y);
}

void pushupall(int x) {
    pushup(x);
    if (!isroot(x)) {
        pushupall(fa[x]);
    }
}

signed main() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> val[i];
    }

    int m; cin >> m;
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) link(x, y);
        if (op == 2) cut(x, y);
        if (op == 3) val[x] = y, pushupall(x);
        if (op == 4) {
            if (findroot(x) != findroot(y)) {
                cout << -1 << '\n';
            } else {
                split(x, y);
                cout << sum[y] << '\n';
            }
        }
    }
}