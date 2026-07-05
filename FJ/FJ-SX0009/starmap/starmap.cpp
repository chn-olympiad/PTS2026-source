#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

void init(int c, int t) { }

struct Bitset {
    std::vector<uint64_t> b;
    Bitset(int n) {b.resize((n + 63) >> 6);}
    void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
    void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
    int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
    void operator^=(const Bitset &B) {
        for (size_t i = 0; i < b.size(); i++)
            b[i] ^= B.b[i];
    }
};

void inv(vector<int> w, vector<Bitset> &G, bool op = 1) {
    sort(w.begin(), w.end());
    if (op) {
        Bitset f(G.size());
        for (auto x : w) f.set(x);
        for (auto x : w) G[x] ^= f, G[x].reset(x);
    }
    for (auto &x : w) ++x;
    invert(w);
}

vector< pair<int, int> > innerSolve(int n, vector< vector<int> > G) {
    vector< vector<int> > res(n, vector<int>(n));
    int m = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) m += G[i][j];
    }
    if (m & 1) {
        for (int i = 2; i < n; ++i) {
            for (int j = 2; j < n; ++j) {
                if (i != j) G[i][j] ^= 1;
            }
        }
        res[0][1] ^= 1;
    }
    vector<int> odd;
    for (int i = 0; i < n; ++i) {
        if (count(G[i].begin(), G[i].end(), 1) % 2) odd.push_back(i);
    }
    for (int i = 0; i < odd.size(); i += 2) {
        int t = (odd[i] == 0 ? (odd[i + 1] == 1 ? 2 : 1) : 0);
        res[t][odd[i]] ^= 1, res[t][odd[i + 1]] ^= 1;
        for (int j = 0; j < n; ++j) {
            if (j != odd[i] && j != odd[i + 1] && j != t) {
                for (int k : {odd[i], odd[i + 1]}) G[j][k] ^= 1, G[k][j] ^= 1;
            }
        }
    }
    for (int i = 1; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (G[i][j]) res[0][i] ^= 1, res[0][j] ^= 1, res[i][j] ^= 1;
        }
    }
    vector< pair<int, int> > ans;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) if (res[i][j] ^ res[j][i]) ans.push_back({i, j});
    }
    return ans;
}

void Solve(int n, int k, vector< vector<int> > _G) {
    int rem_n = n;
    vector<Bitset> G(n, Bitset(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) if (_G[i][j]) G[i].set(j);
    }
    while (n - 3 >= k) {
        vector<int> adj;
        for (int i = 0; i < n; ++i) {
            if (G[n - 1].ask(i)) adj.push_back(i);
        }
        while (adj.size() >= k - 1) {
            vector<int> op = {n - 1};
            for (int i = 0; i < k - 1; ++i) op.push_back(adj.back()), adj.pop_back();
            inv(op, G);
        }
        if (adj.size() % 2) {
            vector<int> op = {n - 1};
            vector<int> usd(n);
            int ty = 0;
            for (int i = 0, j = 0; i < k - 1; ++i) {
                if (!adj.empty() && !ty) op.push_back(adj.back()), usd[adj.back()] = 1, adj.pop_back();
                else {
                    while (usd[j]) ++j;
                    usd[j] = 1, op.push_back(j), adj.push_back(j), ty = 1;
                }
            }
            inv(op, G);
        }
        for (int i = 0; i < adj.size(); i += 2) {
            vector<int> op1 = {n - 1, adj[i]}, op2 = {n - 1, adj[i + 1]};
            for (int j = 0; op1.size() < k; ++j) {
                if (j != adj[i] && j != adj[i + 1]) op1.push_back(j), op2.push_back(j);
            }
            inv(op1, G), inv(op2, G);
        }
        --n;
    }
    vector< vector<int> > nG(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) if (G[i].ask(j)) nG[i][j] = 1;
    }
    vector< pair<int, int> > ans = innerSolve(n, nG);
    for (auto w : ans) {
        vector<int> op;
        for (int i = 0; i < n; ++i) {
            if (i != w.first && i != w.second) op.push_back(i);
        }
        inv(op, G);
    }
}

void starmap(int n, int m, int k, int, vector<int> u, vector<int> v) {
    vector< vector<int> > G(n, vector<int>(n, 1));
    for (int i = 0; i < n; ++i) G[i][i] = 0;
    vector<int> deg(n);
    for (int i = 0; i < m; ++i) --u[i], --v[i], ++deg[u[i]], ++deg[v[i]], G[u[i]][v[i]] = G[v[i]][u[i]] = 0;
    int ty = (k * (k - 1) / 2 % 2 == 0), c = 0;
    vector<int> pnt;
    for (int i = 0; i < n; ++i) {
        if (k % 2 && (n - 1 - deg[i]) % 2) ++c, pnt.push_back(i);
    }
    int ans = n * (n - 1) / 2 - c / 2;
    for (int i = 0; i < pnt.size(); i += 2) G[pnt[i]][pnt[i + 1]] ^= 1, G[pnt[i + 1]][pnt[i]] ^= 1;
    if (ty && (ans - m) % 2) {
        if (!(k % 2)) G[1][2] ^= 1, G[2][1] ^= 1;
        else if (c) {
            int t = (pnt[0] == 0 ? (pnt[1] == 1 ? 2 : 1) : 0);
            G[pnt[0]][pnt[1]] ^= 1, G[pnt[1]][pnt[0]] ^= 1;
            for (int i : {pnt[0], pnt[1]}) G[i][t] ^= 1, G[t][i] ^= 1;
        } else {
            G[0][1] ^= 1, G[1][0] ^= 1, G[0][2] ^= 1, G[2][0] ^= 1, G[1][2] ^= 1, G[2][1] ^= 1;
        }
        ans -= 1 + (k % 2 && !c ? 2 : 0);
    }
    report(ans);
    Solve(n, k, G);
}