#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

namespace
{
    std::mt19937 rnd(std::chrono::steady_clock::now().time_since_epoch().count());
}

void init(int, int)
{
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    vector<vector<unsigned char>> g(n + 1, vector<unsigned char>(n + 1));
    for (int i = 0; i < m; ++i)
    {
        g[u[i]][v[i]] = g[v[i]][u[i]] = 1;
    }
    int best = m * 2;
    vector<vector<int>> res;
    for (int RP = 0; RP < 10000; ++RP)
    {
        int ans = m, ansid = 0;
        vector<vector<int>> rec;
        for (int $ = 0; $ < p; ++$)
        {
            int best = n * n;
            vector<int> chs;
            for (int _ = 0; _ < 40; ++_)
            {
                vector<int> can(n);
                iota(can.begin(), can.end(), 1);
                shuffle(can.begin(), can.end(), rnd);
                can.resize(k);
                int cnt = 0;
                for (int i = 0; i < k; ++i)
                {
                    for (int j = 0; j < i; ++j)
                    {
                        cnt += g[can[i]][can[j]];
                    }
                }
                if (cnt < best)
                {
                    best = cnt, chs = can;
                }
            }
            for (int i = 0; i < k; ++i)
            {
                for (int j = 0; j < i; ++j)
                {
                    g[chs[i]][chs[j]] ^= 1;
                    g[chs[j]][chs[i]] ^= 1;
                }
            }
            m = 0;
            for (int i = 1; i <= n; ++i)
            {
                m += count(g[i].begin(), g[i].end(), 1);
            }
            rec.push_back(chs);
            if (m > ans)
            {
                ans = m, ansid = $ + 1;
            }
        }
        if (ans > best)
        {
            best = ans;
            res = rec;
            rec.erase(rec.begin() + ansid, rec.end());
        }
    }
    report(best / 2);
    for (auto &v : res)
    {
        invert(v);
    }
}
