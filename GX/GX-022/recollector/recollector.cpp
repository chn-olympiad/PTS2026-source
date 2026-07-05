#include<bits/stdc++.h>
#define ll long long
#define Mod 998244353
using namespace std;
int C,T,N;
struct tree
{
    int last,to;
}f[10010];
int head[5010],num=0;
void add(int u,int v)
{
    f[++num].last=head[u];
    f[num].to=v;
    head[u]=num;
}
int siz[5010],fa[5010];
int dep[5010],son[5010];
int len[5010],lens[5010];
void dfs1(int k)
{
    siz[k]=1;
    dep[k]=dep[fa[k]]+1;
    for(int i=head[k];i;i=f[i].last)
    {
        int v=f[i].to;
        if(v==fa[k]) continue;
        fa[v]=k;
        dfs1(v);
        siz[k]+=siz[v];
        lens[k]+=len[v];
        if(!son[k]||siz[v]>siz[son[k]])
            son[k]=v;
    }
    if(son[k]) len[k]=len[son[k]]+1;
    else len[k]=1;
    //cout<<k<<" "<<son[k]<<" "<<dep[k]<<" "<<dep[son[k]]<<endl;
}
double ans[5010];
void dfs2(int k)
{
    for(int i=head[k];i;i=f[i].last)
    {
        int v=f[i].to;
        if(v==fa[k]) continue;
        double no=(double)len[v]/(double)lens[k];
        //cout<<k<<" "<<v<<" "<<lens[k]<<" "<<len[v]<<endl;
        double is=1.0-no;
        ans[v]=ans[k]+is;
        dfs2(v);
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&C,&T);
    while(T--)
    {
        scanf("%d",&N);
        memset(head,0,sizeof(head));num=0;
        for(int i=1;i<=N-1;i++)
        {
            int u,v;scanf("%d%d",&u,&v);
            add(u,v);add(v,u);
        }
        memset(dep,0,sizeof(dep));
        memset(son,0,sizeof(son));
        memset(len,0,sizeof(len));
        memset(lens,0,sizeof(lens));
        dfs1(1);
        memset(ans,0,sizeof(ans));
        dfs2(1);
        double s=0;
        for(int i=1;i<=N;i++)
        {
            s+=ans[i];
            //cout<<"|";
            //printf("%.2f\n",ans[i]);
        }
        printf("%lld\n",(ll)(s*Mod)%Mod);
    }
    return 0;
}
