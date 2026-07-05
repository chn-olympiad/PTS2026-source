#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

int c, t, a[505], id[505][505], ans, mx;
bool f[505][505];
vector<vector<int> > vr;

void init(int _c, int _t)
{
    c = _c, t = _t;
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    vr.clear();
    ans = 0; mx = 0;
    for(int i = 1; i <= 8; i++)
    for(int j = 1; j <= 8; j++) f[i][j] = 0;
    for(int i = 0; i < m; i++) f[u[i]][v[i]] = f[v[i]][u[i]] = 1;

    for(int s = 1; s < (1 << n); s++)
    {
        if(__builtin_popcount(s) != k) continue;
        vector<int> aoao;
        for(int i = 1; i <= n; i++)
            if((s >> (i - 1)) & 1) aoao.push_back(i);
        vr.push_back(aoao);
    }

    for(int i = 1; i <= n; i++)
    for(int j = i + 1; j <= n; j++)
        mx += f[i][j];

    int z = vr.size();
    for(int s = 1; s < (1 << z); s++)
    {
        for(int i = 0; i < z; i++)
        {
            if(!((s >> i) & 1)) continue;
            for(auto p : vr[i])
            for(auto q : vr[i])
                if(p != q) f[p][q] ^= 1;
        }
        int cs = 0;
        for(int i = 1; i <= n; i++)
        for(int j = i + 1; j <= n; j++)
            cs += f[i][j];
        if(mx < cs) mx = cs, ans = s;
        for(int i = 0; i < z; i++)
        {
            if(!((s >> i) & 1)) continue;
            for(auto p : vr[i])
            for(auto q : vr[i])
                if(p != q) f[p][q] ^= 1;
        }
    }
    report(mx);
    for(int i = 0; i < z; i++)
    {
        if(!((ans >> i) & 1)) continue;
        invert(vr[i]);
    }
    return;
}
