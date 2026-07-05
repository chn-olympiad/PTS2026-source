#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=3e4+5;
int a[15][15];
int opt;
void init(int c,int t)
{
    opt=c;
    return;
}
std::vector<int> perm(int n)
{
    vector<int>as(n);
    if(opt==11||opt==12)
    {
        int id=n-2;
        for(int i=0;i<n-1;i++)
        {
            int now=query(i+1,n-1);
            as[i]=now;
            if(now==0)
            {
                id=i;
                break;
            }
        }
        for(int i=n-1;i>id;i--)
        {
            int now=query(0,i-1);
            as[i]=now;
        }
        return as;
    }
    else
    {
        for(int i=0;i<n;i++) as[i]=i;
        for(int i=0;i<n;i++)
            for(int j=i;j<n;j++)
                a[i][j]=query(i,j);
        do
        {
            int flag=1;
            for(int i=0;i<n;i++)
            {
                vector<int>vis(n+2);
                int now=0;
                for(int j=i;j<n;j++)
                {
                    vis[as[j]]=1;
                    while(vis[now]) now++;
                    if(now!=a[i][j])
                    {
                        flag=0;
                        break;
                    }
                }
                if(!flag) break;
            }
            if(flag) return as;
        }while(next_permutation(as.begin(),as.end()));
        return as;
    }
    return as;
}
