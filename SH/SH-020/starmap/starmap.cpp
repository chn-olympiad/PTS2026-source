#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
struct Bitset {
    std::vector<uint64_t> b;
    Bitset() {}
    Bitset(int n) {b.resize((n + 63) >> 6);}
    void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
    void flip(int x) {b[x >> 6] ^= 1ull << (x & 63);}
    void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
    int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
    void operator^=(const Bitset &B) {
        for (size_t i = 0; i < b.size(); i++)
            b[i] ^= B.b[i];
    }
    int count() {
        int r = 0;
        for (size_t i = 0; i < b.size(); i++)
            r += __builtin_popcountll(b[i]);
        return r;
    }
};
const int N = 305, NN = 505, M = N * N / 2;
int cv, ccce;
vector<int> vec[NN * NN / 2];
int id[N][N], tot, in[NN];
bool e[NN][NN];
inline void flip(int u, int v) {
    if (u > v) swap(u, v);
    e[u][v] ^= 1;
    if (e[u][v]) ++in[u], ++in[v], ++ccce;
    else --in[u], --in[v], --ccce;
}
inline void flip(int u, int v, int w) {
    vec[++cv] = {u, v, w};
    flip(u, v), flip(v, w), flip(w, u);
}
inline bool ex(int u, int v) {
    if (u > v) swap(u, v);
    return e[u][v];
}
int nvec;
Bitset b[M], qb[M], qc[M], bb;
int per[M];
bool vis[N], cur[N];
inline void cal(int x) {
    sort(vec[x].begin(), vec[x].end());
    int k = vec[x].size();
    for (int i = 0; i < k; ++i)
        for (int j = i + 1; j < k; ++j)
            b[x].set(per[id[vec[x][i]][vec[x][j]]]);
}
inline pair<int, Bitset> calc(Bitset bb, int m, vector<int> &u, vector<int> &v) {
    for (int i = 0; i < tot; ++i) per[i] = i;
    random_shuffle(per, per + tot);
    bb = Bitset(tot);
    for (int i = 0; i < m; ++i) {
        if (u[i] > v[i]) swap(u[i], v[i]);
        bb.set(per[id[u[i]][v[i]]]);
    }
    for (int i = 1; i <= nvec; ++i) b[i] = Bitset(tot);
    for (int i = 0; i < tot; ++i) qb[i] = qc[i] = Bitset(tot);
    for (int i = 1; i <= nvec; ++i) {
        cal(i);
        Bitset tb = b[i];
        Bitset tc = Bitset(tot);
        tc.set(i - 1);
        for (int j = 0; j < tot; ++j) {
            if (!tb.ask(j)) continue;
            if (!qb[j].ask(j)) {
                qb[j] = tb;
                qc[j] = tc;
                break;
            }
            tb ^= qb[j];
            tc ^= qc[j];
        }
    }
    Bitset ccc = Bitset(tot);
    for (int i = 0; i < tot; ++i) {
        if (bb.ask(i)) continue;
        if (!qb[i].ask(i)) continue;
        bb ^= qb[i], ccc ^= qc[i];
    }
    return make_pair(bb.count(), ccc);
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    memset(in, 0, sizeof(in)), cv = 0, ccce = 0;
    if (k == 3) {
        memset(e, 0, sizeof(e));
        for (int i = 0; i < m; ++i) flip(u[i], v[i]);
        while (true) {
            int u = 0, v = 0;
            for (int i = 1; i <= n; ++i)
                if (in[i] <= n - 3) {
                    u = i;
                    break;
                }
            if (u == 0) break;
            for (int i = 1; i <= n; ++i)
                if (!ex(u, i) && i != u) {
                    if (v == 0) v = i;
                    else flip(u, v, i), v = 0;
                }
        }
        int s = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = i + 1; j <= n; ++j)
                if (ex(i, j)) ++s;
        report(s);
        for (int i = 1; i <= cv; ++i) invert(vec[i]);
        return;
    }
    if (n <= 8) {
        tot = nvec = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = i + 1; j <= n; ++j)
                id[i][j] = tot++;
        for (int i = 1; i <= k + 2; ++i)
            for (int j = i + 1; j <= k + 2; ++j) {
                vector<int>().swap(vec[++nvec]);
                for (int l = 1; l <= k + 2; ++l)
                    if (l != i && l != j) vec[nvec].push_back(l);
            }
        for (int i = k + 3; i <= n; ++i)
            for (int j = 1; j < i; ++j) {
                vector<int>().swap(vec[++nvec]);
                int l = j, t = k - 1;
                while (t--) {
                    vec[nvec].push_back(l);
                    if (++l == i) l = 1;
                }
                vec[nvec].push_back(i);
            }
        pair<int, Bitset> ans = calc(bb, m, u, v);
        for (int t = 1; t <= 1000; ++t) {
            auto ret = calc(bb, m, u, v);
            if (ans.first < ret.first) ans = ret;
        }
        report(ans.first);
        for (int i = 1; i <= nvec; ++i)
            if (ans.second.ask(i - 1)) invert(vec[i]);
        return;
    }
    for (int i = 0; i < m; ++i) ++in[u[i]], ++in[v[i]];
    int ans = n * (n - 1) / 2;
    if (k & 1) {
        ans = 0;
        int cnt = 0;
        for (int i = 1; i <= n; ++i)
            ans += in[i] + (((n - 1 - in[i]) >> 1) << 1), cnt += in[i] & 1;
        if (cnt == n && k % 4 == 1) ans -= 4;
        ans >>= 1;
    }
    if ((k * (k - 1) / 2) % 2 == 0 && (m & 1) != (ans & 1)) --ans;
    report(ans);
}
