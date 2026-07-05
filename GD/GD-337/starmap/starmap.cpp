#include "starmap.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}
int fa[100005];
int find(int x)
{
    if(fa[x]!=x)fa[x]=find(fa[x]);
    return fa[x];
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    std::iota(fa+1,fa+n+1,1);
    int res=n;
    for(int i=0;i<m;i++)
    {
        if(find(v[i])==find(u[i]))continue;
        fa[find(v[i])]=find(u[i]);
        res--;
    }
    report(res);
}
