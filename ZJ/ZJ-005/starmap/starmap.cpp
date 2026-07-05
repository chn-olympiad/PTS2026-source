#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
namespace {
    const int N = 505;
    const int M = 2500, E = M * 4 + 10;
    int du[N], id[N][N], a[N], cnt;
    bool vis[N][N];
    bool used[E];
    bitset<M> f[M];
    bitset<M> wt;
    bitset<E> g[M];
    vector<int> vec[E];
    bitset<M * 100> seg;
    pair<int, int> by[M * 100];
    int tot;
    inline int ftep(const vector<int> &ew) {
        vec[++tot] = ew;
        return tot;
    }
    int st[E], top;
    mt19937_64 rng(random_device{}());
    inline void ins(bitset<M> &c, const vector<int> &updlist) {
        top = 0;
        for (int i = cnt; i; i--) if (c.test(i)) {
            // st[++top] = i;
            if (!used[i]) {
                used[i] = 1;
                bitset<E> T;
                T.reset();
                T.set(ftep(updlist));
                for (int j = 1; j <= top; j++) T ^= g[st[j]];
                f[i] = c, g[i] = T;
                // cerr << "find youmo:" << i << ' ' << c.test(i) << endl;
                for (int i = 1; i <= tot; i++)
                    if (T.test(i)) {
                        // cerr << "find need:";
                        // for (int v : vec[i]) cerr << v << ' ';
                        // cerr << endl;
                    }
                return;
            }
            c ^= f[i], st[++top] = i;
            if (!c.any()) return;
        }
    }
    inline bool check(bitset<M> c) {
        top = 0;
        for (int i = cnt; i; i--)
            if (c.test(i) ^ wt.test(i)) {
                if (!used[i]) return 0;
                c ^= f[i], st[++top] = i;
            }
        assert(c == wt);
        bitset<E> hoe;
        hoe.reset();
        for (int i = 1; i <= top; i++) hoe ^= g[st[i]];
        for (int i = 1; i <= tot; i++)
            if (hoe.test(i)) {
                vector<int> jug = vec[i];
                // cerr << "report: ";
                // for (int v : jug) cerr << v << ' ';
                // cerr << endl;
                invert(jug);
            }
        return 1;
    }
    inline int getoe(int u, int v) { return u > v ? id[v][u] : id[u][v]; }
    int cn;
    inline void getep(int u) {
        pair<int, int> c = by[u];
        for (int i = 1; i <= cn; i++)
            if (i != c.first && i != c.second && seg.test(getoe(i, c.first))) {
                seg.flip(getoe(i, c.first));
                invert({i, c.first, c.second});
                getep(getoe(i, c.second));
                return;
            }
        for (int i = 1; i <= cn; i++)
            if (i != c.first && i != c.second && seg.test(getoe(i, c.second))) {
                seg.flip(getoe(i, c.second));
                invert({i, c.second, c.first});
                getep(getoe(i, c.first));
                return;
            }
        seg.flip(u);
    }
};
void init(int c, int t) { return; }
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    cn = n;
    memset(used, 0, sizeof(used));
    tot = 0;
    for (int i = 1; i <= n; i++) du[i] = 0;
    int s = 0;
    for (int i = 0; i < m; i++) du[u[i]] ^= 1, du[v[i]] ^= 1;
    for (int i = 1; i <= n; i++) s += du[i];
    int ans = n * (n - 1) / 2;
    if (k & 1) {
        int ep = ((n & 1) ? (s) : (n - s));
        ans -= ep / 2;
    }
    if ((k * (k - 1) / 2) & 1 ^ 1) {
        if ((m & 1) != (ans & 1)) {
            if ((k & 1) && (ans == (n * (n - 1) / 2))) ans -= 3;
            else --ans;
        }
    }
    report(ans);
    if (n <= 70) {
        cnt = 0;
        bitset<M> st;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++) id[i][j] = ++cnt;
        for (int i = 0; i < m; i++) {
            if (u[i] > v[i]) swap(u[i], v[i]);
            st.set(id[u[i]][v[i]]);
        }
        wt.reset();
        for (int i = 1; i <= cnt; i++) wt.set(i);
        vector<int> dux;
        if (k & 1) {
            int las = 0;
            for (int i = 1; i <= n; i++)
                if ((du[i] & 1) == (n & 1)) {
                    dux.push_back(i);
                    if (!las) las = i;
                    else wt.reset(id[las][i]), las = 0;
                }
        }
        if ((k * (k - 1) / 2) & 1 ^ 1) {
            if ((m & 1) != (wt.count() & 1)) {
                if (k & 1) {
                    if (dux.size()) {
                        int repos = -1;
                        for (int i = 1; i <= n; i++)
                            if (i != dux[0] && i != dux[1]) repos = i;
                        // cerr << "find size:" << wt.count() << endl;
                        if (repos < dux[0]) wt.reset(id[repos][dux[0]]); else wt.reset(id[dux[0]][repos]);
                        if (repos < dux[1]) wt.reset(id[repos][dux[1]]); else wt.reset(id[dux[1]][repos]);
                        wt.set(id[dux[0]][dux[1]]);
                    } else wt.reset(id[1][2]), wt.reset(id[1][3]), wt.reset(id[2][3]);
                } else wt.reset(1);
            } 
        }
        // for (int i = 1; i <= cnt; i++) cerr << st[i]; cerr << endl;
        // for (int i = 1; i <= cnt; i++) cerr << wt[i]; cerr << endl;
        // cerr << n << ' ' << k << ' ' << m << ' ' << ans << ' ' << wt.count() << endl;
        assert(wt.count() == ans);
        for (int i = 1; i <= n; i++) a[i] = (i <= k);
        vector<int> cow;
        bitset<M> emp;
        int rt = 0;
        cow.resize(k);
        while (double(clock()) / CLOCKS_PER_SEC <= 5.4) {
            shuffle(a + 1, a + n + 1, rng);
            emp.reset();
            int cure = 0;
            for (int i = 1; i <= n; i++)
                if (a[i]) cow[cure++] = i;
            for (int i = 1; i <= n; i++)
                if (a[i])
                    for (int j = i + 1; j <= n; j++)
                        if (a[j]) emp.set(id[i][j]);
            ins(emp, cow);
            if ((++rt % 20 == 0) && check(st)) return; 
        }
    } else if (k == 3) {
        cnt = 0;
        bitset<M * 100> st;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++) by[id[i][j] = ++cnt] = {i, j};
        // cerr << "find cnt:" << cnt << endl;
        st.reset(), seg.reset();
        for (int i = 0; i < m; i++) st.set(id[u[i]][v[i]]);
        for (int i = 1; i <= cnt; i++) st.flip(i);
        for (int i = 1; i <= cnt; i++) if (st.test(i)) getep(i);
    }
}
