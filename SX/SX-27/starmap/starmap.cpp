#include "starmap.h"
void init(int c, int t) 
{
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
    bool st[510][510];
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++) st[i][j] = 0;
    }
    if(k == 2)
    {
        int ans;
        if((n*(n-1)/2) > (m+p)) ans = (m+p);
        else ans = n*(n-1)/2;
        report(ans);
        for(int i = 0; i < m; i++)  st[u[i]][v[i]] = st[v[i]][u[i]] = 1;
        for(int i = 1; i <= n; i++)
        {
            for(int j = i+1; j <= n; j++)
            {
                if(!st[i][j]) 
                {
                    invert(std::vector<int>({i, j}));
                    ans--;
                    if(ans == 0) break;
                }
            }
            if(ans == 0) break;
        }
    }
    else
    {
        int ans = n*(n-1)/2;
        report(ans);
        for(int i = 0; i < m; i++) st[u[i]][v[i]] = st[v[i]][u[i]] = 1;
        // for(int i = 1; i <= n; i++)
        // {
        //     for(int j = i+1; j <= n; j++)
        //     {
        //         if(!st[i][j]) 
        //         {
        //             std::vector<int> a, b, c;
        //             a.push_back(i), a.push_back(j);
        //             b.push_back(i), c.push_back(j);
        //             int tire = 1;
        //             while((tire == i) || (tire == j)) tire++;
        //             b.push_back(tire), c.push_back(tire);
        //             tire++;
        //             for(int z = 3; z <= k; z++)
        //             {
        //                 while((tire == i) || (tire == j)) tire++;
        //                 a.push_back(tire), b.push_back(tire), c.push_back(tire), tire++; 
        //             }
        //             // std::cout << k << " " <<a.size() << '\n';
        //             invert(a);
        //             invert(b), invert(c);
        //         }
        //     }
        // }
    }
}
