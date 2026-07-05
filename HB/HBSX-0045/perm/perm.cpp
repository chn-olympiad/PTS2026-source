#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t)
{
    return ;
}
int N;
int a[1005],b[1005];
bool book[1005],boook[1005];
int now[1005];
vector<int> ans;
void dfs(int x)
{
    if(x==N+1)
    {
        for(int i=0;i<N;i++)
        {
            boook[i]=0;
        }
        for(int i=N;i>=1;i--)
        {
            boook[now[i]]=1;
            int B=0;
            while(boook[B]!=0)
            {
                B++;
            }
            if(B!=b[i])
            {
                return ;
            }
        }
        for(int i=1;i<=N;i++)
        {
            ans.push_back(now[i]);
        }
        return ;
    }
    for(int i=0;i<N;i++)
    {
        if(book[i]==0)
        {
            book[i]=1;
            int A=0;
            while(book[A]!=0)
            {
                A++;
            }
            if(A==a[x])
            {
                now[x]=i;
                dfs(x+1);
                if(ans.size())
                {
                    return ;
                }
            }
            book[i]=0;
        }
    }
    now[x]=0;
}
std::vector<int> perm(int n)
{
    N=n;
    for(int i=1;i<=n;i++)
    {
        a[i]=query(0,i-1);
        b[i]=query(i-1,n-1);
    }
    memset(book,0,sizeof(book));
    ans.clear();
    dfs(1);
    return ans;
}
