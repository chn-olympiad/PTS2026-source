#include <bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define fs first
#define sc second

using namespace std;
using pii = pair<int, int>;

const int maxn = 1e3 + 10;

void init(int c, int t) {
    return;
}

int deg[maxn];
int a[maxn][maxn];
set<int> g[maxn];
int sz;
bitset<maxn> q[maxn];
bitset<maxn> fr[maxn];
int cnt = 0;
int id[maxn][maxn];

bool insert(bitset<maxn> x) {
    bitset<maxn> qwq;
    per(i, sz - 1, 0) {
        if (!x[i]) continue;
        if (!q[i].count()) {
            q[i] = x;
            qwq[cnt++] = 1;
            fr[i] = qwq;
            return 1;
        }
        x ^= q[i];
        qwq ^= fr[i];
    }
    return 0;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    rep(i, 1, n) deg[i] = ((n - 1) & 1), g[i].clear();
        sz = n * (n - 1) / 2, cnt = 0;
    // above clearing
    rep(u, 1, n) rep(v, 1, n) if (u != v) a[u][v] = 1;
    rep(i, 0, m - 1) a[u[i]][v[i]] = a[v[i]][u[i]] = 0;
    rep(u, 1, n) rep(v, 1, n) if (a[u][v]) g[u].insert(v);
    for (int i : u) deg[i] ^= 1;
    for (int i : v) deg[i] ^= 1;
    int c = 0;
    vector<int> f;
    f.push_back(0);
    rep(i, 1, n) if (deg[i]) ++c, f.push_back(i);
    m = n * (n - 1) / 2 - m;
    int w;
    if (!(k & 1)) {
        w = ((k * (k - 1) / 2) & 1) ? 0 : (m & 1); // 最终没有边或者只有一条边
    } else {
        if (!(k * (k - 1) / 2 & 1) && ((m - c / 2) & 1)) {
            if (!c) w = 3; // 剩一个三元环
            else w = c / 2 + 1; // c / 2 - 1 个长为 1 的链，1 个长为 2 的链
        } else {
            w = c / 2;
        }
    }
    report(n * (n - 1) / 2 - w);
    int tmp = sz;
    rep(u, 1, n) rep(v, u + 1, n) id[u][v] = --tmp;
    if (n <= 18) {
        rep(i, 0, sz - 1) q[i].reset(), fr[i].reset();
        vector<int> eri;
        rep(S, 0, (1 << n) - 1) {
            if (__builtin_popcount(S) != k) continue;
            bitset<maxn> sta;
            rep(u, 1, n) {
                rep(v, u + 1, n) {
                    if (!(S >> u - 1 & 1) || !(S >> v - 1 & 1)) continue;
                    sta[id[u][v]] = 1;
                }
            }
            if (insert(sta)) eri.push_back(S);
        }
        bitset<maxn> tar;
        rs: rep(u, 1, n) rep(v, u + 1, n) if (a[u][v]) tar[id[u][v]] = 1;
        if (!(k & 1)) {
            if (!(k * (k - 1) / 2) & 1) tar[id[1][2]] = !tar[id[1][2]];
        } else {
            if (!(k * (k - 1) / 2 & 1) && ((m - c / 2) & 1)) {
                if (!c) {
                    f = {0, 1, 2, 3};
                    tar[id[f[1]][f[2]]] = !tar[id[f[1]][f[2]]];
                    tar[id[f[1]][f[3]]] = !tar[id[f[1]][f[3]]];
                    tar[id[f[2]][f[3]]] = !tar[id[f[2]][f[3]]];
                } else {
                    int y = 0;
                    rep(u, 1, n) if (u != f[c - 1] && u != f[c]) y = u;
                    rep(i, 1, c / 2 - 1) tar[id[f[i * 2 - 1]][f[i * 2]]] = !tar[id[f[i * 2 - 1]][f[i * 2]]];
                    tar[id[min(f[c - 1], y)][max(f[c - 1], y)]] = !tar[id[min(f[c - 1], y)][max(f[c - 1], y)]];
                    tar[id[min(f[c], y)][max(f[c], y)]] = !tar[id[min(f[c], y)][max(f[c], y)]];
                }
            } else {
                rep(i, 1, c / 2) tar[id[f[i * 2 - 1]][f[i * 2]]] = !tar[id[f[i * 2 - 1]][f[i * 2]]];
            }
        }
        bitset<maxn> qwq;
        per(i, sz - 1, 0) {
            if (tar[i]) {
                tar ^= q[i];
                qwq ^= fr[i];
            }
        }
        rep(i, 0, sz - 1) {
            if (qwq[i]) {
                vector<int> qaq;
                rep(u, 1, n) if (eri[i] >> u - 1 & 1) qaq.push_back(u);
                assert(qaq.size() == k);
                invert(qaq);
            }
        }
    } else if (k == 3) {
        while (true) {
            bool fl = 1;
            rep(u, 1, n) if (g[u].size() >= 2) {
                int v = *g[u].begin(), w = *next(g[u].begin());
                invert({u, v, w});
                g[u].erase(v), g[v].erase(u);
                g[u].erase(w), g[w].erase(u);
                if (g[v].find(w) != g[v].end()) {
                    g[v].erase(w), g[w].erase(v);
                } else {
                    g[v].insert(w), g[w].insert(v);
                }
                fl = 0;
            }
            if (fl) break;
        }
    }
}
