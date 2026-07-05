#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

void init(int c, int t)
{
    return;
}

int g[510][510], deg[510];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    memset(g, 0, sizeof(g)), memset(deg, 0, sizeof(deg));
    for(int i = 0;i < m;i++)g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
    if(k == 3)
    {
        for(int i = 1;i <= n;i++)for(int j = 1;j <= n;j++)if(i != j)g[i][j] ^= 1;
        for(int i = 1;i <= n;i++)for(int j = 1;j <= n;j++)deg[i] += g[i][j];
        int ans = 0;
        for(int i = 1;i <= n;i++)ans += (deg[i] % 2);
        report((n * (n - 1) / 2) - ans / 2);
        for(int i = 1;i <= n;i++)
        {
            // if(deg[i] < 2)continue;
            int pre = 0;
            for(int j = 1;j <= n;j++)
            {
                if(g[i][j] && pre)
                {
                    vector <int> v;
                    v.push_back(i), v.push_back(j), v.push_back(pre);
                    invert(v);
                    g[i][j] = g[j][i] = 0;
                    g[i][pre] = g[pre][i] = 0;
                    deg[i] -= 2;
                    if(g[j][pre])
                    {
                        g[j][pre] = g[pre][j] = 0;
                        deg[pre] -= 2, deg[j] -= 2;
                    }
                    else
                    {
                        g[j][pre] = g[pre][j] = 1;
                    }
                    pre = 0;
                }
                if(g[i][j] && !pre)pre = j;
            }
        }
    }
    else
    {
        // if(k % 2 == 0 && k != 2)
        // {
        //     if(n % 4 == 2)report(n * (n - 1) / 2);
        //     else if(n % 4 == 0)report((n - 2) * (n + 1) / 2);
        //     else report((n - 2) * (n + 1) / 2);
        // }
        // else
        // {
        //     for(int i = 1;i <= n;i++)for(int j = 1;j <= n;j++)if(i != j)g[i][j] ^= 1;
        //     for(int i = 1;i <= n;i++)for(int j = 1;j <= n;j++)deg[i] += g[i][j];
        //     // for(int i = 1;i <= n;i++)cout << deg[i] << ' ';
        //     // cout << "\n";
        //     int ans = 0;
        //     for(int i = 1;i <= n;i++)ans += (deg[i] % 2);
        //     report((n * (n - 1) / 2) - ans / 2);
        //     memset(deg, 0, sizeof(deg));
        //     for(int i = 1;i <= n;i++)for(int j = 1;j <= n;j++)if(i != j)g[i][j] ^= 1;
        //     for(int i = 1;i <= n;i++)for(int j = 1;j <= n;j++)deg[i] += g[i][j];
        // }
        int ans = 0;
        vector <vector <int> > inv;
        for(int t = 1;t <= n * (n - 1) / 2;t++)
        {
            for(int i = 0;i < (1 << n);i++)
            {
                if(__builtin_popcount(i) == k)
                {
                    int tot = 0;
                    for(int j = 1;j <= n;j++)for(int l = 1;l <= n;l++)if(l != j && (i & (1 << (j - 1))) && (i & (1 << (l - 1))))tot += g[j][l];
                    if(tot < k * (k - 1) / 2)
                    {
                        vector <int> v;
                        for(int j = 0;j < n;j++)if(i & (1 << j))v.push_back(j + 1);
                        inv.push_back(v);
                        // invert(v);
                        for(int j = 1;j <= n;j++)for(int l = 1;l <= n;l++)if(l != j && (i & (1 << (j - 1))) && (i & (1 << (l - 1))))g[j][l] ^= 1;
                    }
                }
            }
        }
        for(int i = 1;i <= n;i++)for(int j = 1;j <= n;j++)ans += g[i][j];
        report(ans / 2);
        for(int i = 0;i < inv.size();i++)invert(inv[i]);
    }
    return;
}
