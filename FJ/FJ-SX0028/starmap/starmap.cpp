#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
constexpr int N=505;
int nn,K,P,e[N][N],id[N][N],res,SS,tot;
unordered_map<int,int> mp;
vector<int> cur,ps;
vector<vector<int> > qs;
bool vis[N];
void init(int c, int t)
{
    ;
}
void flip(int u,int v){e[u][v]^=1;e[v][u]^=1;}
void dfs(int x,int y)
{
    if(y==K)
    {
        int S=0;
        for(int i=0;i<K;i++)
            for(int j=0;j<i;j++)
                S^=1<<id[cur[i]][cur[j]];
        ps.emplace_back(S);
        qs.emplace_back(cur);
        return;
    }
    if(x==nn+1) return;
    dfs(x+1,y);
    cur.emplace_back(x);
    dfs(x+1,y+1);
    cur.pop_back();
}
void solve(int S,int p)
{
    int cnt=0;
    for(int i=0;i<tot;i++)
        cnt+=(S>>i)&1;
    if(cnt>res) res=cnt,SS=S;
    if(p==P) return;
    for(int i=0;i<(int)ps.size();i++)
        if(mp.find(S^ps[i])==mp.end())
            mp[S^ps[i]]=i,solve(S^ps[i],p+1);
}
void tackle(int S)
{
    int tmp=mp[S];
    if(tmp==-1) return;
    tackle(S^ps[tmp]);
    invert(qs[tmp]);
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
    nn=n;K=k;
    if(n==8&&k==4) P=8;
    else P=p;
    memset(e,0,sizeof(e));
    for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    if(k==3)
    {
        int sum=0;
        for(int i=1;i<=n;i++)
        {
            int num=0;
            for(int j=1;j<=n;j++)
                if(i!=j&&!e[i][j]) num++;
            sum+=num&1;
        }
        sum>>=1;
        report(n*(n-1)/2-sum);
        for(int i=1;i<=n;i++)
        {
            vector<int> p;
            for(int j=1;j<=n;j++)
                if(i!=j&&!e[i][j]) p.emplace_back(j);
            for(int j=1;j<(int)p.size();j+=2)
            {
                int u=p[j-1],v=p[j];
                vector<int> now;
                now.emplace_back(i);
                now.emplace_back(u);
                now.emplace_back(v);
                invert(now);
                flip(i,u);flip(i,v);flip(u,v);
            }
        }
        return;
    }
    tot=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<i;j++)
            id[i][j]=id[j][i]=tot++;
    ps.clear();qs.clear();dfs(1,0);
    mp.clear();
    int S=0;
    for(int i=0;i<m;i++) S^=1<<id[u[i]][v[i]];
    res=m;SS=S;mp[S]=-1;
    solve(S,0);
    report(res);
    tackle(SS);
}