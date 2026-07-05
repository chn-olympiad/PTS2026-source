#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

int c, T;

void init(int C, int t) {
    c = C, T = t;
}

const int N = 505;
vector <int> v;
bitset <N> con[N];
int n, m, k, p, iniS;
int lin[31], ind[30][30];
int sta[1 << 18], ansSta, mxans, state;

bool ins(int x) {
    for (int i = 30; ~i; i--) {
        if (!(x >> i & 1)) continue;
        if (!lin[i]) { lin[i] = x; return 1; }
        x ^= lin[i];
    }
    return 0;
}

void dfs(int st, int nowS) {
    if (st == (int)v.size()) {
        if (__builtin_popcount(nowS) > mxans) {
            mxans = __builtin_popcount(nowS), ansSta = state;
        }
        return ;
    }
    if (__builtin_popcount(nowS) + ((int)v.size() - st) * (k * (k - 1) / 2) <= mxans) return ;
    state ^= (1 << st);
    dfs(st + 1, nowS ^ sta[v[st]]);
    state ^= (1 << st);
    dfs(st + 1, nowS);
}

void solve1() {
    v.clear(), ansSta = state = 0, mxans = m;
    memset(lin, 0, sizeof lin);
    
    for (int S = 0; S < (1 << n); S++) {
        if (__builtin_popcount(S) != k) continue;
        sta[S] = 0;
        for (int u = 0; u < n; u++) if (S >> u & 1)
            for (int v = u + 1; v < n; v++) if (S >> v & 1) {
                sta[S] |= (1 << ind[u][v]);
            }
        if (!ins(sta[S])) continue;
        v.push_back(S);
    }
    // cerr << "! " << v.size() << endl;
    dfs(0, iniS);
    report(mxans);
    for (int i = 0; i < (int)v.size(); i++) {
        if (ansSta >> i & 1) {
            int S = v[i];
            vector <int> op;
            for (int x = 0; x < n; x++)
                if (S >> x & 1) op.push_back(x + 1);
            invert(op);
        }
    }
}

void starmap(int _N, int _M, int _K, int _P, vector <int> _U, vector <int> _V) {
    n = _N, m = _M, k = _K, p = _P, iniS = 0;
    for (int i = 1; i <= n; i++) con[i].reset();
    int cnt = 0;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++)
            ind[u][v] = cnt++;
    for (int i = 0; i < m; i++) {
        _U[i]--, _V[i]--;
        if (_U[i] > _V[i]) swap(_U[i], _V[i]);
        iniS |= (1 << ind[_U[i]][_V[i]]);
    }
    solve1();
}