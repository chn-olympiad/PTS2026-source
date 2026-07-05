#include "starmap.h"
#include <bits/stdc++.h>

const int N1 = 20;
int ces;

void init(int c, int t)
{
    ces = c;
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    int G[N][N];
    memset(G, 0,sizeof(G));
    for (int i = 0; i < u.size(); i++) G[u[i]][v[i]] = 1;
    
}
