#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
constexpr int maxn=5e2+14;

void init(int c, int t)
{

    return;
}
//void report(int c){printf("%d\n",c);}
//void invert(std::vector<int>s) {}
int ans;
vector<vector<int>>caozuo;
vector<int>tmp;
int K;
int M,N;
int cnt;
int edge[maxn][maxn];
void check()
{
    int add=0;
    for(int i=0; i<K; ++i)
    {
        for(int j=i+1; j<K; ++j)
        {


            if(edge[tmp[i]][tmp[j]]==1)
            {
                --add;
            }
            else
            {
                ++add;
            }

        }
    }
    if(add>0)
    {
        ans+=add;
        --cnt;
        caozuo.push_back(tmp);
        for(int i=0; i<K; ++i)
        {
            for(int j=i+1; j<K; ++j)
            {

                edge[tmp[i]][tmp[j]]^=1;

            }
        }
    }
}
void dfs(int node,int cur)
{
    if(cnt==0)
    {
        return ;
    }
    if(cur==K)
    {
        check();
        return ;
    }
    if(node==N+1)
    {
        return ;
    }
    tmp.push_back(node);
    dfs(node+1,cur+1);
    tmp.pop_back();
    dfs(node+1,cur);
}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int> v)
{
    for(int i=1; i<=n; ++i)
    {
        for(int j=1; j<=n; ++j)
        {
            edge[i][j]=0;
        }
    }
    for(int i=0; i<m; ++i)
    {
        edge[u[i]][v[i]]=1;//u < v
    }
    ans=m;
    K=k;
    N=n;
    M=m;
    caozuo.clear();
    cnt=p;
    dfs(1,0);
    report(ans);
    for(vector<int>to_do:caozuo)
    {
        invert(to_do);
    }
}
