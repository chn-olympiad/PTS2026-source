#include <bits/stdc++.h>
#include "starmap.h"
#define N 505
using namespace std;
int num;
void init(int c,int t){num=c;return ;}
int g[N][N];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
    vector<vector<int>>op;
    vector<vector<int>>may;
    op.clear(),may.clear();
    int ans=m;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)g[i][j]=0;
    for(int i=0;i<u.size();i++)
    {
        int a=u[i],b=v[i];
        g[a][b]=g[b][a]=1;
    }
    if(num>=3 && num<=5)
    {
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                if(!g[i][j])
                {
                    vector<int>wt;
                    for(int k=j+1;k<=n;k++)
                    {
                        if(g[i][j]+g[k][i]+g[k][j]==0)
                        {
                            ans+=3;
                            p--;
                            op.push_back(vector<int>{i,j,k});
                            g[i][k]=g[k][i]=g[j][i]=g[i][j]=g[k][j]=g[j][k]=1;
                        }
                        else if(g[i][j]+g[k][i]+g[k][j]==1)may.push_back(vector<int>{i,j,k});
                    }
                }
            }
        }
                                                                                                                                                                                                                                                                                                
        // for(auto it:may)
        // {
        //     int i=it[0],j=it[1],k=it[2];
        //     if(g[i][j]+g[i][k]+g[j][k]==0)
        //     {
        //         // cout<<"2 "<<i<<" "<<j<<" "<<k<<"\n";
        //         p--;
        //         ans+=2;
        //         g[i][j]^=1;
        //         g[j][i]^=1;
        //         g[i][k]^=1;
        //         g[k][i]^=1;
        //         g[j][k]^=1;
        //         g[k][j]^=1;
        //         op.push_back(it);
        //     }
        //     if(p<=0)break;
        // }
    }
    int cnt=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=1+i;j<=n;j++)
        {
            cnt+=g[i][j];   
        }
    }
    report(ans);
    for(auto it:op)invert(it);
    return;
}
