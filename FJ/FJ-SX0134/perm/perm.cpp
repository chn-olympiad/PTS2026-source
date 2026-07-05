#include <bits/stdc++.h>
#include "perm.h"

using namespace std;
int d[1145][1145];
int s[1145];
bool water[1145];

/*
void dfs(int l,int r,bool f,int la)
{
    if(!f)
    {
        int q=query(l,l);
        if(q!=la)dfs(l+1,r,0,la+1);
        int x=-1;
        for(int i=l+1;i<=r;i++)
        {
            int v=query(l,i);
            if(v!=q)
            {
                x=i;
                break;
            }
            q=v;
        }
        d[x]=la;
        dfs(l,x-1,0,la+1);
        dfs(x+1,r,1,la+1);
    }
    else
    {
        int q=query(r,r);
        if(q!=la)dfs(l+1,r,0,la+1);
        int x=-1;
        for(int i=l+1;i<=r;i++)
        {
            int v=query(l,i);
            if(v!=q)
            {
                x=i;
                break;
            }
            q=v;
        }
        d[x]=la;
        dfs(l,x-1,0,la+1);
        dfs(x+1,r,1,la+1);
    }
}*/
void init(int c, int t) {

    return;
}
std::vector<int> perm(int n) {
    //dfs(0,n-1,0,0);
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
    //can I freopen
    memset(d,0,sizeof(d));
    memset(water,0,sizeof(water));
    for(int j=0;j<n;j++)
        {
            s[j]=-1;
        }
        int cnt=0;
        d[0][0]=0;
        if(query(0,0)==1)
        {
            d[0][0]=1;
            s[0]=cnt++;
            water[0]=1;
        }

        for(int j=1;j<n;j++)
        {
            d[0][j]=query(0,j);
            if(d[0][j]!=d[0][j-1])
            {
                water[cnt]=1;
                s[j]=cnt;
                cnt=d[0][j];
            }
        }

    for(int i=1;i<n;i++)
    {
        for(int j=i;j<n;j++)
        {
            d[i][j]=query(i,j);
            if(d[i-1][j]!=d[i][j])
            {
                s[i-1]=d[i][j];
                water[d[i][j]]=1;
            }
        }
    }
    int t=0;
    for(int j=0;j<n;j++)
    {
            if(s[j]==-1)
            {
                while(1)
                {
                    if(water[t]==0)
                    {
                        water[t]=1;
                        s[j]=t;
                        break;
                    }
                    t++;
                }
            }
    }
    std::vector<int>aa;
    for(int j=0;j<n;j++)
    {
        aa.push_back(s[j]);
    }
    return aa;
}

