#include "starmap.h"
#include <bits/stdc++.h>
int C,T;
void init(int c, int t)
{
    C=c;
    T=t;
    return;
}
int d[510], adj[510][510];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    for(int i=1; i<=n; i++)
    {
        for(int j=1; j<=n; j++)
        {
            adj[i][j] = 0;
        }
    }
    for(int i=1; i<=n; i++) d[i] = 0;
    for(int i=1; i<=m; i++)
    {
        adj[u[i]][v[i]] = adj[v[i]][u[i]] = 1;
        d[u[i]]++;
        d[v[i]]++;
    }
    int rep = 0;
    for(int i=1; i<=n; i++)
    {
        rep += (n-1-d[i])%2;
        lef += n-1-d[i];
    }
    report(n*(n-1)/2-rep/2);
    for(int i=1; i<=n; i++)
    {
        int last = 0;
        for(int j=1; j<=n; j++)
        {
            if(!adj[i][j] && i != j)
            {
                if(!last) last = j;
                else
                {
                    std::vector<int> s;
                    s.push_back(i);
                    s.push_back(last);
                    s.push_back(j);
                    invert(s);
                    adj[i][j] = adj[j][i] = 1;
                    adj[i][last] = adj[last][i] = 1;
                    adj[j][last] = adj[last][j] = adj[last][j]^1;
                    last = 0;
                }
            }
        }
    }
    return;
}
