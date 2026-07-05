#include<bits/stdc++.h>
#include"starmap.h"
#define pii std::pair<int,int>
#define maxn 505
int n,m,k,p,ans,d[maxn],cnt,head[maxn],now;
bool vis[maxn*maxn],a[maxn][maxn];
struct edge{int nxt,v;}e[maxn*maxn];
void report(int c);
void invert(std::vector<int> s);
void init(int c, int t)
{

}
inline void add(int u,int v)
{
    ++d[u],++d[v];
    e[++cnt] = {head[u],v},head[u] = cnt;
    e[++cnt] = {head[v],u},head[v] = cnt;
}
inline void dfs(int u,int pre)
{
    for(int v;v = e[head[u]].v,head[u];)
    {
        if(vis[head[u]]){head[u] = e[head[u]].nxt;continue;}
        vis[head[u]] = vis[head[u]^1] = 1;
        head[u] = e[head[u]].nxt;
        if(pre&&u!=pre&&v!=pre)invert({u,v,pre});
        //if(pre)printf("%d %d %d\n",u,v,pre);
        dfs(v,pre?pre:u);
    }
}
void starmap(int N,int M,int K,int P,std::vector<int>U,std::vector<int>V)
{
    n = N,m = M,k = K,p = P,ans = 0,cnt = 1;
    for(int i = 1;i<=n;++i)
        for(int j = 1;j<=n;++j)
            a[i][j] = 1;
    for(int i = 1;i<=n;++i)d[i] = 0;
    for(int i = 0;i<m;++i)
        a[U[i]][V[i]] = a[V[i]][U[i]] = 0;
    for(int i = 1;i<=n;++i)
        for(int j = i+1;j<=n;++j)
            if(a[i][j])add(i,j);
    for(int i = 1;i<=n;++i)ans+=(d[i]&1);
    report((n*(n-1)-ans)>>1);
    for(int i = 1;i<=n;++i)if(d[i]&1)dfs(i,0);
    for(int i = 1;i<=n;++i)dfs(i,0);
    memset(head+1,0,sizeof(int)*n);
    //printf("%d\n",(n*(n-1)-ans)>>1);
}
// std::vector<int>U,V;
// int N,M,K,P;
// int main()
// {
//     freopen("starmap4.in","r",stdin);
//     int c,t;
//     scanf("%d%d",&c,&t);
//     while(t--)
//     {
//         scanf("%d%d%d%d",&N,&M,&K,&P);
//         for(int i = 1,u,v;i<=M;++i)
//         {
//             scanf("%d%d",&u,&v);
//             U.push_back(u);
//             V.push_back(v);
//         }
//         starmap(N,M,K,P,U,V);
//         U.clear(),V.clear();
//     }
// }
