#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int cnt[N];
int ask1(int pos,int u,int v,int r)
{
    if(u==v)return 1;
    if(u==pos||v==pos)return(r>=2?1:0);
    return(r>=3?1:0);
}
void work1()
{
    int n,q;
    cin>>n;
    for(int i=1,u,v;i<n;i++)cin>>u>>v,cnt[u]++,cnt[v]++;
    int pos;
    for(int i=1;i<=n;i++)
        if(cnt[i]==n-1)pos=i;
    cin>>q;
    for(int s,t,ox,oy,r;q;q--)
    {
        cin>>s>>t>>ox>>oy>>r;
        if(!ox&&!oy)cout<<ask1(pos,s,t,r)<<'\n';
        if(!ox&&oy)
        {
            if(s==t)cout<<ask1(pos,s,t,r)<<'\n';
            else
            {
                if(s==pos||t==pos)cout<<ask1(pos,s,s,r)+ask1(pos,s,t,r)<<'\n';
                else cout<<ask1(pos,s,s,r)+ask1(pos,s,pos,r)+ask1(pos,s,t,r)<<'\n';
            }
        }
        if(ox&&!oy)
        {
            if(s==t)cout<<ask1(pos,s,t,r)<<'\n';
            else
            {
                if(s==pos||t==pos)cout<<ask1(pos,s,t,r)+ask1(pos,t,t,r)<<'\n';
                else cout<<ask1(pos,s,t,r)+ask1(pos,pos,t,r)+ask1(pos,t,t,r)<<'\n';
            }
        }
        if(ox&&oy)
        {
            if(s==t)cout<<ask1(pos,s,t,r)<<'\n';
            else
            {
                if(s==pos||t==pos)cout<<ask1(pos,s,s,r)+ask1(pos,s,t,r)+ask1(pos,t,s,r)+ask1(pos,t,t,r)<<'\n';
                else cout<<ask1(pos,s,s,r)+ask1(pos,pos,s,r)+ask1(pos,t,s,r)+
                       ask1(pos,s,pos,r)+ask1(pos,pos,pos,r)+ask1(pos,t,pos,r)+
                       ask1(pos,s,t,r)+ask1(pos,pos,t,r)+ask1(pos,t,t,r)<<'\n';
            }
        }
    }
}
vector<int>e[N];
void build(int u,int v){e[u].emplace_back(v);}
int fa[N],dep[N],siz[N],son[N];
void GetFa(int u,int f)
{
    fa[u]=f,dep[u]=dep[f]+1,siz[u]=1;
    for(int v:e[u])
    {
        if(v==f)continue;
        GetFa(v,u),siz[u]+=siz[v];
        if(siz[v]>siz[son[u]])son[u]=v;
    }
}
int top[N];
void GetTop(int u,int tp)
{
    top[u]=tp;
    if(son[u])GetTop(son[u],tp);
    for(int v:e[u])
        if(v!=fa[u]&&v!=son[u])GetTop(v,v);
}
int LCA(int u,int v)
{
    while(top[u]!=top[v])
    {
        if(dep[top[u]]<dep[top[v]])swap(u,v);
        u=fa[top[u]];
    }
    if(dep[u]<dep[v])return u;
    return v;
}
void work2()
{
    int n,q;
    cin>>n;
    for(int i=1,u,v;i<n;i++)cin>>u>>v,build(u,v),build(v,u);
    cin>>q;
    GetFa(1,0),GetTop(1,1);
    for(int s,t,ox,oy,r;q;q--)
    {
        cin>>s>>t>>ox>>oy>>r;
        if(!ox&&!oy)cout<<(s==t?1:0)<<'\n';
        if(!ox&&oy)cout<<"1\n";
        if(ox&&!oy)cout<<"1\n";
        if(ox&&oy)cout<<dep[s]+dep[t]-2*dep[LCA(s,t)]+1<<'\n';
    }
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;
    cin>>c;
    if(c==1)work1();
    else if(c==2)work2();
    return 0;
}