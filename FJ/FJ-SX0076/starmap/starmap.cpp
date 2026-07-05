#include "starmap.h"
const int N = 505;
void init(int c, int t)
{
    return;
}
int G[N][N], d[N];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    for (int i = 1; i <= n; i ++)
    {
        d[i] = 0;
        for (int j = 1; j <= n; j ++)G[i][j] = 0;
    }
    for (int i = 0; i < m; i ++)
    {
        G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
        d[u[i]] ++;
        d[v[i]] ++;
    }
    int res = n * (n - 1) / 2;
    if (k == 2)report(res);
    else
    {
        for (int i = 1; i <= n; i ++)res -= (k & 1) && d[i];
        report(res);
    }
    std::vector<int> ans;
    for (int i = 1; i <= k; i ++)ans.push_back(i);
    for (int i = 1; i <= p; i ++)invert(ans);
}
