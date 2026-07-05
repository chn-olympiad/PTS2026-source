#include "starmap.h"
#include <bits/stdc++.h>
#define pb push_back
using namespace std;
void init(int c, int t) 
{
    return;
}
const int N = 505;
bool g[N][N];
int n, k, d[N];
vector <int> dt;
vector <vector <int>> oper; 
void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v) 
{
    oper.clear(); ::n = n; ::k = k; int ans = n * (n - 1) / 2;
    memset(g, 0, sizeof(g)); memset(d, 0, sizeof(d)); dt.clear();
    for (int i = 0; i < m; i++) g[u[i]][v[i]] = 1, d[u[i]]++, d[v[i]]++;
    for (int i = 1; i <= n; i++) if (!((d[i] ^ n) & 1)) dt.pb(i);
    ans -= (int)dt.size() / 2; report(ans); 
    for (int i = 0; i < (int)dt.size(); i += 2) g[dt[i]][dt[i+1]] ^= 1;
    for (int i = 1; i <= n; i++)
    {
        int u = 0;
        for (int j = i + 1; j <= n; j++)
            if (!g[i][j])
            {
                if (!u) u = j;
                else
                {
                    vector <int> vec = {i, u, j};
                    invert(vec);
                    g[i][j] ^= 1; g[i][u] ^= 1; g[u][j] ^= 1;
                }
            }
    }
}