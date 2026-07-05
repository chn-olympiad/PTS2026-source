#include <bits/stdc++.h>
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
using namespace std;

const int N = 200100;

namespace sub1 {
    int n, m, rt;
    int d[N];

    void MAIN() {
        scanf("%d", &n);
        for(int i = 1; i < n; i++) {
            int a, b; scanf("%d%d", &a, &b);
            d[a]++, d[b]++;
        }
        for(int i = 1; i <= n; i++) {
            if(d[i] > 1) rt = i;
        }
        scanf("%d", &m);
        while(m--) {
            int s, t, o1, o2, r;
            scanf("%d%d%d%d%d", &s, &t, &o1, &o2, &r);
            set<int> X, Y;
            if(o1) {
                if(s != t) X.insert(rt);
                X.insert(s), X.insert(t);
            } else X.insert(s);
            if(o2) {
                if(s != t) Y.insert(rt);
                Y.insert(s), Y.insert(t);
            } else Y.insert(t);
            int ans = 0;
            for(int x : X) for(int y : Y) {
                int ff;
                if(x == y) ff = 1;
                else if(x == rt) ff = 2;
                else if(y == rt) ff = 2;
                else ff = 3;
                ans += (ff <= r);
            }
            printf("%d\n", ans);
        }
    }
}

namespace sub2 {
    int n, m;
    int h[N], e[N << 1], ne[N << 1], idx;
    void add(int a, int b) {
        e[idx] = b, ne[idx] = h[a], h[a] = idx++;
        e[idx] = a, ne[idx] = h[b], h[b] = idx++;
    }
    int dep[N], fa[N][18];
    void pre(int x, int l) {
        dep[x] = dep[l] + 1, fa[x][0] = l;
        for(int i = 1; i < 18; i++) fa[x][i] = fa[fa[x][i - 1]][i - 1];
        for(int i = h[x]; ~i; i = ne[i]) if(e[i] != l) pre(e[i], x);
    }
    int LCA(int x, int y) {
        if(dep[x] < dep[y]) swap(x, y);
        for(int i = 17; i >= 0; i--) 
            if(dep[fa[x][i]] >= dep[y]) x = fa[x][i];
        if(x == y) return y;
        for(int i = 17; i >= 0; i--)
            if(fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
        return fa[y][0];
    }

    void MAIN() {
        memset(h, -1, sizeof h);
        scanf("%d", &n);
        for(int i = 1; i < n; i++) {
            int a, b; scanf("%d%d", &a, &b);
            add(a, b);
        }
        pre(1, 0);
        scanf("%d", &m);
        while(m--) {
            int s, t, o1, o2, r;
            scanf("%d%d%d%d%d", &s, &t, &o1, &o2, &r);
            if(o1 == 1) {
                if(o2 == 1) {
                    int lca = LCA(s, t);
                    printf("%d\n", dep[s] + dep[t] - dep[lca] - dep[fa[lca][0]]);
                } else puts("1");
            } else {
                if(o2 == 1) puts("1");
                else puts(s == t ? "1" : "0");
            }
        }
    }
}

int main() {
    FILE("industry");
    int tid; scanf("%d", &tid);
    if(tid == 1) sub1::MAIN();
    else if(tid == 2) sub2::MAIN();
    return 0;
}