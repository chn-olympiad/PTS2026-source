#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

const int N = 509;

int e[N][N], id[N][N];

void flip(int x, int y)
{
    if (x > y)
        swap(x, y);
    e[x][y] ^= 1;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int cnt = 0;
    for (int i = 1;i <= n;++ i)
        for (int j = 1;j <= n;++ j)
            e[i][j] = 0;
    for (int i = 0;i < m;++ i)
        e[u[i]][v[i]] = 1;
    for (int i = 1;i <= n;++ i)
        for (int j = i + 1;j <= n;++ j)
            id[i][j] = ++ cnt;
    if (k == 2)
    {
        report(n * (n - 1) / 2);
        for (int i = 1;i <= n;++ i)
            for (int j = i + 1;j <= n;++ j)
                if (!e[i][j])
                    invert({i, j});
    }
    else if (k == 3)
    {
        int mx = 0, pos = 0;
        for (int i = 1;i <= n;++ i)
        {
            for (int i = 1;i <= n;++ i)
                for (int j = 1;j <= n;++ j)
                    e[i][j] = 0;
            for (int i = 0;i < m;++ i)
                e[u[i]][v[i]] = 1;
            for (int u = 1;u <= n;++ u)
                for (int v = u + 1;v <= n;++ v)
                    if (u != i && v != i && !e[u][v])
                        e[u][v] = 1, flip(i, u), flip(v, i);
            int lst = 0;
            for (int j = 1;j <= n;++ j)
                if (j != i && !e[i][j])
                {
                    if (!lst)
                        lst = j;
                    else
                        flip(j, lst), flip(i, j), flip(i, lst), lst = 0;
                }
            int tot = 0;
            for (int i = 1;i <= n;++ i)
                for (int j = i + 1;j <= n;++ j)
                    tot += e[i][j];
            if (tot > mx)
                pos = i, mx = tot;
        }
        {
            int i = pos;
            for (int i = 1;i <= n;++ i)
                for (int j = 1;j <= n;++ j)
                    e[i][j] = 0;
            for (int i = 0;i < m;++ i)
                e[u[i]][v[i]] = 1;
            vector < vector < int > > ans;
            for (int u = 1;u <= n;++ u)
                for (int v = u + 1;v <= n;++ v)
                    if (u != i && v != i && !e[u][v])
                        e[u][v] = 1, flip(i, u), flip(v, i), ans.push_back({u, v, i});
            int lst = 0;
            for (int j = 1;j <= n;++ j)
                if (j != i && !e[i][j])
                {
                    if (!lst)
                        lst = j;
                    else
                        flip(j, lst), flip(i, j), flip(i, lst), ans.push_back({i, j, lst}), lst = 0;
                }
            report(mx);
            for (auto it : ans)
                invert(it);
        }
    }
}
