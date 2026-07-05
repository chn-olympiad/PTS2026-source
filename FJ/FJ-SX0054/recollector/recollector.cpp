#include<bits/stdc++.h>
#define mod 998244353
using namespace std;
long long n,head[5010],ecnt=0;
long long siz[5010],dep[5010],mxdep[5010];
struct edge{
    int v,nx;
}e[10010];
inline void add(int u,int v)
{
    e[++ecnt].v=v;
    e[ecnt].nx=head[u];
    head[u]=ecnt;
    return;
}
void dfs1(int p,int fath)
{
    siz[p]=1;
    for(int i=head[p];i;i=e[i].nx)
        if(e[i].v!=fath)
        {
            dep[e[i].v]=dep[p]+1;
            dfs1(e[i].v,p);

        }
}
int main()
{
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>n;
    int u,v;for(int i=1;i<=n;i++)cin>>u>>v,add(u,v),add(v,u);
    dfs1(1,0);
}
/*
重在参与。
40min 发现思路错了。
去 T2 了。
*/
