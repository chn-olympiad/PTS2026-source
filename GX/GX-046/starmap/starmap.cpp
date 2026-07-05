#include <bits/stdc++.h>
#include "starmap.h"

const int N = 5e2 + 5, M = 3e5 + 5;
int C, cnt, ans, invcnt;
bool e[N][N], f[N][N], ff[M];

void init(int c, int t)
{
    C = c;
    return;
}

void inv(int i, int j, int k)
{
    e[i][j] ^= 1, e[j][k] ^= 1, e[i][k] ^= 1;
    e[j][i] ^= 1, e[k][j] ^= 1, e[k][i] ^= 1;
    // opr[++cnt][0] = i, opr[cnt][1] = j, opr[cnt][2] = k;
}

void inv2(std::vector<int> u)
{
    for(int x = 0; x < u.size(); x++)
    {
        for(int y = x + 1; y < u.size(); y++)
        {
            e[x][y] ^= 1, e[y][x] ^= 1;
        }
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    memset(e, 0, sizeof(e));
    memset(f, 0, sizeof(f));
    ans = cnt = invcnt = 0;
    for(int x = 0; x < m; x++) e[u[x]][v[x]] = e[v[x]][u[x]] = 1;
    if(C >= 5 && C <= 7)
    {
        for(int x = 2; x <= n; x++)
        {
            for(int y = x + 1; y <= n; y++)
            {
                if(!e[x][y]) inv(1, x, y), f[x][y] = 1;
                // opr[++cnt][0] = 1, opr[cnt][1] = x, opr[cnt][2] = y;
            }
        }
        for(int x = 2; x <= n; x++)
        {
            for(int y = x + 1; y <= n; y++)
            {
                if(!e[1][x] && !e[1][y]) inv(1, x, y), f[x][y] ^= 1;
            }
        }
        for(int x = 1; x <= n; x++)
        {
            for(int y = x + 1; y <= n; y++)
            {
                if(e[x][y]) ++ans;
            }
        }
        // printf("ans: %d\n", ans);
        report(ans);
        // for(int x = 1; x <= cnt; x++) if(!f[opr[x][1]][opr[x][2]]) invert(std::vector<int>{opr[x][0], opr[x][1], opr[x][2]});
        for(int x = 1; x <= n; x++)
        {
            for(int y = x + 1; y <= n; y++)
            {
                if(f[x][y]) invert(std::vector<int>{1, x, y}), ++invcnt;
            }
        }
        // printf("invcnt = %d\n", invcnt);
        return;
    }
    std::vector<int> tmp(k);
    for(int x = 0; x < k; x++) tmp[x] = x + 1;
    for(int x = k - 1; x <= n; x++)
    {
        for(int y = x + 1; y <= n; y++)
        {
            if(e[x][y]) continue;
            tmp[k - 2] = x, tmp[k - 1] = y;
            int i = 0;
            for(int z = 0; z < k; z++) i += (1 << (tmp[z] - 1));
            inv2(tmp);
            // printf("i = %d\n", i);
            ff[i] = 1;
        }
    }
    for(int x = k - 1; x <= n; x++)
    {
        for(int y = x + 1; y <= n; y++)
        {
            tmp[k - 2] = x, tmp[k - 1] = y;
            int i = 0;
            for(int z = 0; z < k; z++) i += (1 << (tmp[z] - 1));
            int cnt1 = 1;
            for(int z = 1; z <= k - 2; z++) cnt1 += e[x][z] ? 1 : -1;
            for(int z = 1; z <= k - 2; z++) cnt1 += e[y][z] ? 1 : -1;
            if(cnt1 > 0) inv2(tmp), ff[i] ^= 1;
        }
    }
    for(int x = 1; x <= n; x++)
    {
        for(int y = x + 1; y <= n; y++)
        {
            if(e[x][y]) ++ans;
        }
    }
    report(ans);
    for(int x = 0; x < M; x++)
    {
        if(ff[x])
        {
            std::vector<int> tmp(k);
            int cnt1 = 0;
            for(int y = 0; y < n; y++) if(ff[x] & (1 << y)) tmp[++cnt1] = y + 1;
            invert(tmp);
        }
    }
}
