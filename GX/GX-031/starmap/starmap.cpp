#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int ma[505][505];
int fa[505], sz[505];
int get(int x) { return x == fa[x] ? x : fa[x] = get(fa[x]); }
void merge(int u, int v, int& tot)
{
    int fu = get(u), fv = get(v);
    if (fu == fv) { return; }
    --tot;
    if (sz[fu] < sz[fv]) { swap(fu, fv); }
    fa[fv] = fu;
    sz[fu] += sz[fv];
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            ma[i][j] = 1;
        }
    }
    for (int i = 0; i < m; ++i)
    {
        if (u[i] > v[i]) { swap(u[i], v[i]); }
        ma[u[i]][v[i]] = 0;
    }
    int tot = n;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            if (ma[i][j])
            {
                merge(i, j, tot);
            }
        }
    }
    report(n * (n - 1) / 2 - tot);
}
