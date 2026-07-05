

#include "perm.h"
// #include <cstdio>
// #include <assert.h>

using namespace std;

void init (int c, int t) {return;}

namespace {
    vector<int> res;
    bool vis[30009];
    vector<int> pl, ql;
}
vector<int> perm (int n) {
    res.clear(), res.resize(n, -1);
    for (int i = 0; i < n; i++) vis[i] = 0;
    int t = n, a;
    int id;
    for (int i = 1; i < n; i++) {
        a = query(i, n - 1);
        if (a != t) res[i - 1] = a, t = a;
        if (!a) {id = i; break;}
    }
    t = query(0, id - 1);
    for (int i = id; i < n - 1; i++) {
        a = query(0, i);
        if (a != t) res[i] = t, t = a;
    }
    res[n - 1] = t;
    for (int v : res)
        if (~v) vis[v] = true;
    int p = id - 2, q = id;
    pl.clear(), ql.clear();
    for (int i = p; i >= 0; i--)
        if (~res[i]) pl.push_back(res[i]);
    for (int i = q; i < n; i++)
        if (~res[i]) ql.push_back(res[i]);
    int pi = 0, qi = 0;
    while (pi < pl.size() && res[p] == pl[pi]) pi++, p--;
    while (qi < ql.size() && res[q] == ql[qi]) qi++, q++;
    for (int i = 0; i < n; i++)
        if (!vis[i]) {
            if (pi < pl.size() && i > pl[pi]) {
                res[p] = i, p--;
                while (pi < pl.size() && res[p] == pl[pi]) pi++, p--;
            }
            else {
                // assert(qi < ql.size() && i > ql[qi]);
                res[q] = i, q++;
                while (qi < ql.size() && res[q] == ql[qi]) qi++, q++;
            }
        }
    return res;
}