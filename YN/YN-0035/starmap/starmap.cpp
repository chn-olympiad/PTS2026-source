#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) 
{
    return;
}

int G[510][510];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) 
{
    memset(G, 0, sizeof(G));

    for(int i = 1; i <= n; i++)
    {
        G[i][i] = 1;
    }

    for(int i = 0; i < m; i++)
    {
        G[u[i]][v[i]] = 1;
        G[v[i]][u[i]] = 1;
    }

    if(k == 2)
    {
        report(min(n * (n - 1) / 2, p + m));

        for(int i = 1; i <= n; i++)
        {
            for(int j = i + 1; j <= n; j++)
            {
                if(p == 0)
                {
                    return;
                }
                if(G[i][j] == 0)
                {
                    invert({i, j});
                    p--;
                }
            }
        }
    }
    else if(k == 3)
    {
        vector<vector<int>> ans;

        while(1)
        {
            int cnt = 0;
            for(int i = 1; i <= n; i++)
            for(int j = i + 1; j <= n; j++)
            for(int k = j + 1; k <= n; k++)
            {
                if(p == 0)
                {
                    goto lst;
                }
                if(p >= 0 && G[i][j] + G[j][k] + G[i][k] <= 1)
                {
                    ans.push_back({i, j, k});
                    p--;
                    // fprintf(stderr, "%d %d %d\n", i, j, k);
                    G[i][j] ^= 1;
                    G[j][k] ^= 1;
                    G[i][k] ^= 1;
                    
                    G[j][i] ^= 1;
                    G[k][j] ^= 1;
                    G[k][i] ^= 1;

                    cnt++;
                }
            }

            lst:
            if(cnt == 0 || p == 0)
            {
                break;
            }
        }

        int Max = 0;
        for(int i = 1; i <= n; i++)
        {
            for(int j = i + 1; j <= n; j++)
            {
                Max += G[i][j];
            }
        }

        report(Max);

        for(auto k : ans)
        {
            invert(k);
        }
    }
}

// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -fsanitize=undefined,address