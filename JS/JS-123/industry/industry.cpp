#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
int n,m,dis[maxn],fa[maxn][20],dep[maxn];
vector<int> t[maxn];
//vector<auto> v[maxn];
void dfs(int u,int f)
{
    dep[u]=dep[f]+1;
    dis[u]=dep[u];
    fa[u][0]=f;
    for(int j=1;(1<<j)<=dep[u];j++)
    {
        fa[u][j]=fa[fa[u][j-1]][j-1];
    }
    for(auto v:t[u])
    {
        if(v==f)
            continue;
        dfs(v,u);
    }
}
int lca(int u,int v)
{
    if(dep[u]<dep[v])
        swap(u,v);
    int k=log2(n);
    for(int j=k;j>=0;j--)
    {
        if(dep[fa[u][j]]>=dep[v])
            u=fa[u][j];
    }
    if(u==v)
        return u;
    for(int j=k;j>=0;j--)
    {
        if(fa[u][j]!=fa[v][j])
        {
            u=fa[u][j];
            v=fa[v][j];
        }
    }
    return fa[u][0];
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int c;
    cin>>c;
    cin>>n;
    int a3=-1,a4=-1,a5=0;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        if(u==a3 || u==a4)
        {
            a5=u;
        }
        if(v==a3 || v==a4)
        {
            a5=v;
        }
        a3=u;
        a4=v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    dfs(1,0);
    if(c==1)
    {
        cin>>m;
        while(m--)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0 && oy==0)
            {
                if(s==a5 && t!=a5)
                {
                    if(2<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                else if(s==a5 && t==a5)
                {
                    if(1<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                else if(s!=a5 && t==a5)
                {
                    if(2<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                else if(s!=a5 && t!=a5 && s!=t)
                {
                    if(3<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                else if(s!=a5 && t!=a5 && s==t)
                {
                    if(1<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
            }
            else if(ox==1 && oy==0)
            {
                if(s==a5 && t==a5)
                {
                    if(1<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t==a5)
                {
                    if(r>=2)
                        cout<<2<<"\n";
                    else if(r>=1)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s==a5 && t!=a5)
                {
                    if(r>=2)
                        cout<<2<<"\n";
                    else if(r>=1)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t!=a5 && s==t)
                {
                    if(1<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t!=a5 && s!=t)
                {
                    if(r>=3)
                        cout<<3<<"\n";
                    else if(r>=2)
                        cout<<2<<"\n";
                    else if(r>=1)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
            }
            else if(ox==0 && oy==1)
            {
                if(s==a5 && t==a5)
                {
                    if(1<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t==a5)
                {
                    if(r>=2)
                        cout<<2<<"\n";
                    else if(r>=1)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s==a5 && t!=a5)
                {
                    if(r>=2)
                        cout<<2<<"\n";
                    else if(r>=1)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t!=a5 && s==t)
                {
                    if(1<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t!=a5 && s!=t)
                {
                    if(r>=3)
                        cout<<3<<"\n";
                    else if(r>=2)
                        cout<<2<<"\n";
                    else if(r>=1)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
            }
            else
            {
                if(s==a5 && t==a5)
                {
                    if(1<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t==a5)
                {
                    if(r>=2)
                        cout<<4<<"\n";
                    else if(r>=1)
                        cout<<2<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s==a5 && t!=a5)
                {
                    if(r>=2)
                        cout<<4<<"\n";
                    else if(r>=1)
                        cout<<2<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t!=a5 && s==t)
                {
                    if(1<=r)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
                if(s!=a5 && t!=a5 && s!=t)
                {
                    if(r>=3)
                        cout<<9<<"\n";
                    else if(r>=2)
                        cout<<7<<"\n";
                    else if(r>=1)
                        cout<<3<<"\n";
                    else
                        cout<<0<<"\n";
                }
            }
        }
    }
    else if(c==2 || c==0)
    {
        cin>>m;
        while(m--)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0 && oy==0)
            {
                if(s==t)
                    cout<<1<<"\n";
                else
                    cout<<0<<"\n";
            }
            else if(ox==0 && oy==1)
            {
                cout<<1<<"\n";
            }
            else if(ox==1 && oy==0)
            {
                cout<<1<<"\n";
            }
            else
            {
                int xa=lca(s,t);
                int ans=dis[s]+dis[t]-dis[xa]-dis[fa[xa][0]];
                cout<<ans<<"\n";
            }
        }
    }
    return 0;
}
