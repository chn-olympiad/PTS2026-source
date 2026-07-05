#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t)
{
    return;
}

bool mp[510][510];
vector<vector<int> > hist;

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    int i, j;
    int cnt = 0;
    for (i = 1; i <= m; i++)
    {
        mp[u[i]][v[i]] = 1;
    }
    for (i = 1; i <= n; i++)
    {
        for (j = i + 1; j <= n; j++)
        {
            for (k = j + 1; k <= n; k++)
            {
                if (mp[i][j] || mp[i][k] || mp[j][k]) continue;
                mp[i][j] = mp[i][k] = mp[j][k] = 1;
                m += 3;
                cnt++;
                hist.push_back({i, j, k});
                if (cnt >= p)
                {
                    report(m);
                    for (auto i : hist)
                    {
                        invert(i);
                    }
                    return;
                }
            }
        }
    }
    while (1)
    {
        bool flag = 1;
        for (i = 1; i <= n; i++)
        {
            for (j = i + 1; j <= n; j++)
            {
                if (mp[i][j]) for (k = j + 1; k <= n; k++)
                {
                    if (mp[i][k] || mp[j][k]) continue;
                    mp[i][k] = mp[j][k] = 1;
                    mp[i][j] = 0;
                    m++;
                    cnt++;
                    hist.push_back({i, j, k});
                    flag = 0;
                    if (cnt >= p)
                    {
                        report(m);
                        for (auto i : hist)
                        {
                            invert(i);
                        }
                        return;
                    }
                    break;
                }
            }
        }
        if (flag)
        {
            report(m);
            for (auto i : hist)
            {
                invert(i);
            }
            return;
        }
    }
}
