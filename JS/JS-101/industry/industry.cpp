#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn=1e5+5;
int n,m,dep[maxn],f[maxn],top[maxn];
int sz[maxn],son[maxn];
vector<int>t[maxn];
bool cmp(int x,int y)
{
    return t[x].size()>t[y].size();
}
void dfs1(int u,int fa)
{
    dep[u]=dep[fa]+1;
    f[u]=fa;
    sz[u]=1;
    for(auto v:t[u])
    {
        if(v==fa) continue;
        dfs1(v,u);
        if(sz[v]>sz[son[u]]) son[u]=v;
    }
}
void dfs2(int u,int tp)
{
    top[u]=tp;
    if(son[u]) dfs2(son[u],tp);
    for(auto v:t[u])
    {
        if(v==f[u]||v==son[u]) continue;
        dfs2(v,v);
    }
}
int lca(int x,int y)
{
    while(top[x]!=top[y])
    {
        if(dep[top[x]]<dep[top[y]]) swap(x,y);
        x=f[top[x]];
    }
    if(dep[x]<dep[y]) return x;
    return y;
}
void solve1()
{
    int ct;
    for(int i=1;i<=n;i++) if(t[i].size()!=1) ct=i;
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        vector<int>x;
        vector<int>y;
        if(ox==0) x.push_back(s);
        else
        {
            x.push_back(ct);
            if(s!=ct) x.push_back(s);
            if(t!=ct) x.push_back(t);
        }
        if(oy==0) y.push_back(t);
        else
        {
            y.push_back(ct);
            if(s!=ct) y.push_back(s);
            if(t!=ct) y.push_back(t);
        }
        int ans=0;
        for(auto i:x)
        {
            for(auto j:y)
            {
                int now=0;
                if(i==j) now=1;
                else if(i==ct||j==ct) now=2;
                else now=3;
                if(now<=r) ans++;
            }
        }
        cout<<ans<<'\n';
    }
}
void solve2()
{
    dfs1(1,0);
    dfs2(1,1);
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        if(ox==1&&oy==1)
        {
            int l=lca(s,t);
            cout<<dep[s]+dep[t]-2*dep[l]+1<<'\n';
        }
        else if(ox==0&&oy==0&&s!=t)cout<<"0\n";
        else cout<<"1\n";
    }
}
void solve3()
{
    for(int i=1;i<=n;i++) sort(t[i].begin(),t[i].end(),cmp);
    dfs1(1,0);
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
        if(s==t) cout<<"1\n";
        else if(son[s]==t||son[t]==s) cout<<"1\n";
        else cout<<"0\n";
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int c; cin>>c;
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v; cin>>u>>v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    if(c==1)
    {
        solve1();
        return 0;
    }
    if(c==2)
    {
        solve2();
        return 0;
    }
    if(c==3||c==4)
    {
        solve3();
        return 0;
    }
    return 0;
}
