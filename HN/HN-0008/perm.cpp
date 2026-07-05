#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;

void init(int c, int t) {}

const int kn = 3e4 + 10;
int p[kn], fa[kn];
bool vis[kn];

int find(int x) {
    while (x != fa[x])
        x = fa[x] = fa[fa[x]];
    return x;
}

void assign(int i, int v) {
    p[i] = v;
    fa[v] = v + 1;
}

vector<int> perm(int n) {
    vector<pair<int, int>> pref, suf;
    int last = n;
    for (int i = n - 2; i >= -1; --i) {
        int x = i < 0 ? 0 : query(0, i);
        if (x < last)
            suf.push_back({i + 1, x}), last = x;
        if (!x) {
            last = n;
            rep (j, 1, i + 1) {
                x = query(j, n - 1);
                if (x < last)
                    pref.push_back({j - 1, x}), last = x;
            }
            pref.push_back({i + 1, 0});
            break;
        }
    }
    memset(p, 0, sizeof(p));
    rep (i, 0, n)
        fa[i] = i;
    for (auto [i, v] : pref)
        assign(i, v);
    for (auto [i, v] : suf)
        assign(i, v);
    rep (i, 1, sz(pref) - 1)
        rep (j, pref[i - 1].first + 1, pref[i].first - 1)
            assign(j, find(pref[i - 1].second));
    rep (i, 1, sz(suf) - 1)
        rep (j, suf[i].first + 1, suf[i - 1].first - 1)
            assign(j, find(suf[i - 1].second));
    return vector<int>(p, p + n);
}