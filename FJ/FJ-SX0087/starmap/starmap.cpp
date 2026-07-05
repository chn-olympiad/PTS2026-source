#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int d[505][505];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    memset(d,0,sizeof d);
    vector<vector<int> >op;
    int ans=m;
    for(int i=0;i<m;i++)d[u[i]][v[i]]=d[v[i]][u[i]]=1;
    //0 link
    for(int i=1;i<=n;i++)
    {
        for(int j=i+1;j<=n;j++)
        {
            for(int k=j+1;k<=n;k++)
            {
                //if(i==j||j==k||i==k)continue;
                if(d[i][j]||d[j][k]||d[i][k])continue;
                if(p)
                {
                    ans+=3;
                    d[i][j]=d[j][i]=d[j][k]=d[k][j]=d[i][k]=d[k][i]=1;
                    p--;
                    vector<int>x;
                    x.push_back(i);
                    x.push_back(j);
                    x.push_back(k);
                    op.push_back(x);
                }
                else break;
            }
            if(!p)break;
        }
        if(!p)break;
    }
    for(int i=1;i<=n;i++)
    {
        for(int j=i+1;j<=n;j++)
        {
            for(int k=j+1;k<=n;k++)
            {
                //if(i==j||j==k||i==k)continue;
                if(d[i][j]||d[i][k]||!d[j][k])continue;
                if(p)
                {
                    ans++;
                    d[i][j]=d[j][i]=d[i][k]=d[k][i]=1;
                    d[j][k]=d[k][j]=0;
                    p--;
                    vector<int>x;
                    x.push_back(i);
                    x.push_back(j);
                    x.push_back(k);
                    op.push_back(x);
                }
                else break;
            }
            if(!p)break;
        }
        if(!p)break;
    }
    report(ans);
    for(auto t:op)
        invert(t);
}
