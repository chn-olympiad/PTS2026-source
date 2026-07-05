#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

struct Bitset {
    vector<unsigned long long> b;
    Bitset(int n) { b.resize((n + 63) >> 6); }
    inline void set(int x) { b[x >> 6] |= 1ull << (x & 63); }
    inline void flip(int x) { b[x >> 6] ^= 1ull << (x & 63); }
    inline void reset(int x) { b[x >> 6] &= ~(1ull << (x & 63)); }
    inline int test(int x) {return b[x >> 6] >> (x & 63) & 1;}
    void operator ^= (const Bitset &B) {
        for (size_t i = 0; i < b.size(); i++) b[i] ^= B.b[i];
    }
    int count() {
        int r = 0;
        for (size_t i = 0; i < b.size(); i++)
            r += __builtin_popcountll(b[i]);
        return r;
    }
};

void init(int c, int t) {}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    vector<vector<int>> id(n + 1, vector<int>(n + 1)); int tot = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = i + 1; j <= n; j++) {
            id[i][j] = id[j][i] = tot++;
        }
    }
    if (k == 3) {
        Bitset res(tot);
        for (int i = 0; i < m; i++) res.set(id[u[i]][v[i]]);
        set<pair<int, int>> ans;
        for (int i = 1; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (!res.test(id[i][j])) {
                    ans.emplace(i, j);
                    res.flip(id[i][j]);
                    res.flip(id[i][n]);
                    res.flip(id[j][n]);
                }
            }
        }
        for (int i = 1; i < n; i++) {
            if (res.test(id[i][n])) continue;
            int j = i + 1;
            for (; j < n && res.test(id[j][n]); j++);
            if (j >= n) break;
            pair<int, int> tmp = make_pair(i, j);
            if (ans.count(tmp)) ans.erase(tmp);
            else ans.emplace(tmp);
            res.flip(id[i][j]);
            res.flip(id[i][n]);
            res.flip(id[j][n]);
        }
        report(res.count());
        for (auto _ : ans) invert(vector<int>({ n, _.first, _.second }));
        return ;
    }
    vector<Bitset> b(tot, tot);
    vector<set<int>> st(tot);
    auto insert = [&](Bitset x, int k) -> void {
        set<int> tmp; tmp.emplace(k);
        for (int i = 0; i < tot; i++) {
            if (!x.test(i)) continue;
            if (b[i].test(i)) {
                x ^= b[i];
                for (int j : st[i]) {
                    if (tmp.count(j)) tmp.erase(j);
                    else tmp.emplace(j);
                }
            }
            else { b[i] = x, st[i] = tmp; break; }
        }
    };
    vector<vector<int>> a;
    for (int s = 1; s < 1 << n; s++) {
        if (__builtin_popcount(s) != k) continue;
        vector<int> tmp; Bitset x(tot);
        for (int i = 0; i < n; i++) if (s >> i & 1) tmp.emplace_back(i + 1);
        for (int u : tmp) for (int v : tmp) if (u != v) x.set(id[u][v]);
        insert(x, a.size()), a.emplace_back(tmp);
    }
    Bitset x(tot), res(tot); set<int> ops;
    vector<Bitset> ub; vector<set<int>> ust;
    for (int i = 0; i < tot; i++) {
        if (!b[i].test(i)) continue;
        ub.emplace_back(b[i]), ust.emplace_back(st[i]);
    }
    int ucnt = ub.size();
    for (int i = 0; i < m; i++) x.set(id[u[i]][v[i]]); res = x;
    for (int s = 1; s < 1 << ucnt; s++) {
        Bitset y = x; set<int> tmp;
        for (int i = 0; i < ucnt; i++) {
            if (~s >> i & 1) continue; y ^= ub[i];
            for (int j : ust[i]) {
                if (tmp.count(j)) tmp.erase(j);
                else tmp.emplace(j);
            }
        }
        if (y.count() > res.count()) res = y, ops = tmp;
    }
    report(res.count());
    for (int x : ops) invert(a[x]);
}

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
./starmap

11110
 1110
  110
   10
    0
*/