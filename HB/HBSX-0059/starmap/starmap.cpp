#include "starmap.h"
void init(int c, int t) {
    return;
}
int ans,vis[505],vis1[505],a[505][505];
std::vector<int> vv[250005];
void dfs(int x,int k,int n,int cont)
{
    if(x>k)
    {
        if(ans<cont)
        {
            ans = cont;
            memcpy(vis1,vis,sizeof(vis));
        }
        return;
    }
    for(int i = 1;i<=n;i++)
    {
        if(vis[i]==0)
        {
            for(int j = 1;j<=n;j++)
            {
                if(vis[j]==1)
                {
                    if(a[i][j]==0)
                    {
                        cont++;
                    }
                    else
                    {
                        cont--;
                    }
                }
            }
            vis[i] = 1;
            dfs(x+1,k,n,cont);
            vis[i] = 0;
            for(int j = 1;j<=n;j++)
            {
                if(vis[j]==1)
                {
                    if(a[i][j]==0)
                    {
                        cont--;
                    }
                    else
                    {
                        cont++;
                    }
                }
            }
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if(k==2)
    {
        report(std::min((n*(n-1)/2),m+p));
        memset(a,0,sizeof(a));
        for(int i = 0;i<u.size();i++)
        {
            a[u[i]][v[i]] = 1;
            a[v[i]][u[i]] = 1;
        }
        for(int i = 1;i<=n;i++)
        {
            for(int j = i+1;j<=n;j++)
            {
                if(p==0)
                {
                    return;
                }
                if(a[i][j]==0)
                {
                    a[i][j] = 1;
                    invert(std::vector<int>{i, j});
                    p--;
                }
            }
        }
        return;
    }
    else
    {
        memset(a,0,sizeof(a));
        for(int i = 0;i<u.size();i++)
        {
            a[u[i]][v[i]] = 1;
            a[v[i]][u[i]] = 1;
        }
        int f = 0;
        for(int i = 1;i<=p;i++)
        {
            ans = 0;
            memset(vis,0,sizeof(vis));
            memset(vis1,0,sizeof(vis1));
            dfs(1,k,n,0);
            if(ans==0)
            {
                break;
            }
            m+=ans;
            for(int j = 1;j<=n;j++)
            {
                if(vis1[j]==1)
                {
                    vv[i].push_back(j);
                    for(int k = j+1;k<=n;k++)
                    {
                        if(vis1[k]==1)
                        {
                            a[j][k]^=1;
                            a[k][j]^=1;
                        }
                    }
                }
            }
            f = i;
        }
        report(m);
        for(int i = 1;i<=f;i++)
        {
            invert(vv[i]);
        }
    }
}
