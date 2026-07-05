#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 509;
bool e[N][N];
void init(int c, int t)
{
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    int ans = n * (n - 1) / 2;
    memset(e, 0, sizeof e);
    for (int i = 0; i < m; ++i) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;
    for (int u = 1; u <= n; ++u)
    {
        int cur = 0;
        for (int v = u + 1; v <= n; ++v) if (!e[u][v])
        {
            if (!cur) cur = v;
            else
            {
                e[cur][v] ^= 1;
                cur = 0;
            }
        }
        if (cur) --ans;
    }
    report(ans);
}