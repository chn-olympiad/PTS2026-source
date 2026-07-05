#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int MAXN = 510;
bool f[MAXN][MAXN];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) 
{
    memset(f, false, sizeof f);
    for(int i = 0; i < u.size(); ++i)
    {
        f[u[i]][v[i]] = f[v[i]][u[i]] = true;
    }
    if (k == 3)
    {
        vector<vector<int>> op;
        for(int i = 1; i < n; ++i)
        {
            int h = i + 1;
            for(int j = 1; j < i; ++j)
            {
                if (f[j][i]) continue;
                f[j][i] ^= 1;
                f[i][h] ^= 1;
                f[j][h] ^= 1;
                op.push_back({j, i, h});
            }
        }
        vector<int> e;
        for(int i = 1; i < n; ++i) if (!f[i][n]) e.push_back(i);
        for(int i = 1; i < e.size(); i += 2)
        {
            op.push_back({e[i - 1], e[i], n});
        }
        int ans = n * (n - 1) / 2 - (e.size() + 1) / 2;
        report(ans);
        for(auto t : op) invert(t);
        return;
    }
    vector<int> op;
    int tot = 0;
    while (tot < p)
    {
        ++tot;
        int maxn = -1;
        int maxS = 0;
        for(int S = 1; S < (1 << n); ++S)
        {
            int cnt = 0;
            for(int i = 0; i < n; ++i) if (S & (1 << i)) ++cnt;
            //cout << n << ' ' << S << ' ' << cnt << '\n';
            if (cnt != k) continue;
            int sum = 0;
            for(int i = 0; i < n; ++i)
            {
                if (~S & (1 << i)) continue;
                for(int j = i + 1; j < n; ++j)
                {
                    if (~S & (1 << j)) continue;
                    sum += f[i + 1][j + 1];
                }
            }
            int w = cnt * (cnt - 1) / 2 - sum - sum;
            if (maxn < w) 
            {
                maxn = w;
                maxS = S;
            }
        }
        if (!maxS) break;
        for(int i = 0; i < n; ++i)
        {
            if (~maxS & (1 << i)) continue;
            for(int j = i + 1; j < n; ++j)
            {
                if (~maxS & (1 << j)) continue;
                //cout << i << ' ' << j << '\n';
                f[i + 1][j + 1] ^= 1;
            }
        }
        op.push_back(maxS);
    }
    int ans = 0;
    for(int i = 1; i <= n; ++i)
    {
        for(int j = i + 1; j <= n; ++j) ans += f[i][j];
    }
    report(ans);
    for(auto p : op)
    { 
        vector<int> e;
        for(int i = 0; i < n; ++i) if (p & (1 << i)) e.push_back(i + 1);
        invert(e);
    }
}
