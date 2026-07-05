#include<bits/stdc++.h>
using namespace std;
const int maxn=2e5+5;
int c,n,m;
int dep[maxn],siz[maxn],siz1[maxn];
int p[maxn][30];
int d[2005][2005];
vector<int>g[maxn];
set<int>st;
void dfs(int u,int fa)
{
    dep[u]=dep[fa]+1;
    p[u][0]=fa;
    for(int i=1;i<=25;i++)
        p[u][i]=p[p[u][i-1]][i-1];
    for(int i=0;i<g[u].size();i++)
    {
        int v=g[u][i];
        if(v==fa) continue;
        dfs(v,u);
    }
}
inline int lca(int x,int y)
{
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=25;i>=0;i--)
        if(dep[p[x][i]]>=dep[y])
            x=p[x][i];
    if(x==y) return x;
    for(int i=25;i>=0;i--)
        if(p[x][i]!=p[y][i])
        {
            x=p[x][i];
            y=p[y][i];
        }
    return p[x][0];
}
inline void check(int x,int y)
{
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[p[x][0]]>=dep[y])
        {
            st.insert(x);
            x=p[x][0];
        }
    while(p[x][0]!=p[y][0])
        {
            st.insert(x);
            st.insert(y);
            x=p[x][0];
            y=p[y][0];
        }
    st.insert(x);
    st.insert(y);
    st.insert(p[x][0]);
}
inline void dfs1(int u,int fa)
{
    siz[u]=1;
    siz1[u]=1;
    for(int i=0;i<g[u].size();i++)
    {
        int v=g[u][i];
        if(v==fa) continue;
        dfs1(v,u);
        siz[u]+=siz[v];
        siz1[u]+=siz[v];
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    if(c==2)
    {
        dfs(1,0);
        /*
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)
                cout<<i<<" "<<j<<" "<<lca(i,j)<<"\n";
        */
        cin>>m;
        while(m--)
        {
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            if(s==t) cout<<1<<"\n";
            else if(!o1 && !o2) cout<<0<<"\n";
            else if(!o1 || !o2) cout<<1<<"\n";
            else
            {
                int l=lca(s,t);
                cout<<dep[s]+dep[t]-2*dep[l]+1<<"\n";
            }
        }
    }
    else if(c==1)
    {

        int pp=0;
        for(int i=1;i<=n;i++)
            if(g[i].size()==n-1)
                pp=i;
        cin>>m;
        while(m--)
        {
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            if(s==t) cout<<1<<"\n";
            else if(s==pp)
            {
                if(!o1 && !o2) cout<<(r>=2)<<"\n";
                else if(!o1) cout<<(r>=1)+(r>=2)<<"\n";
                else if(!o2) cout<<(r>=2)+(r>=1)<<"\n";
                else cout<<(r>=1)+(r>=2)+(r>=1)+(r>=2)<<"\n";
            }
            else if(t==pp)
            {
                if(!o1 && !o2) cout<<(r>=2)<<"\n";
                else if(!o1) cout<<(r>=1)+(r>=2)<<"\n";
                else if(!o2) cout<<(r>=2)+(r>=1)<<"\n";
                else cout<<(r>=1)+(r>=2)+(r>=1)+(r>=2)<<"\n";
            }
            else
            {
                if(!o1 && !o2) cout<<(r>=3)<<"\n";
                else if(!o1) cout<<(r>=1)+(r>=2)+(r>=3)<<"\n";
                else if(!o2) cout<<(r>=3)+(r>=2)+(r>=1)<<"\n";
                else cout<<(r>=1)+(r>=2)*2+2*((r>=1)+(r>=2)+(r>=3))<<"\n";
            }
        }
    }
    else
    {
        for(int i=1;i<=n;i++)
        {
            dfs1(i,0);
            sort(siz1+1,siz1+n+1);
            int tot=unique(siz1+1,siz1+n+1)-siz-1;
            for(int j=1;j<=n;j++)
                d[i][j]=lower_bound(siz1+1,siz1+n+1,siz[j])-siz1;
        }
        dfs(1,0);
        cin>>m;
        while(m--)
        {
            int s,t,o1,o2,r,ans=0;
            cin>>s>>t>>o1>>o2>>r;
            st.clear();
            if(!o1 && !o2) cout<<(r>=d[s][t])<<"\n";
            else
            {
                check(s,t);
                if(!o1)
                {
                    for(auto i:st)
                        ans+=(r>=d[s][i]);
                    cout<<ans<<"\n";
                }
                else if(!o2)
                {
                    for(auto i:st)
                        ans+=(r>=d[i][t]);
                    cout<<ans<<"\n";
                }
                else
                {
                    for(auto i:st)
                        for(auto j:st)
                            ans+=(r>=d[i][j]);
                    cout<<ans<<"\n";
                }
            }
        }
    }
    return 0;
}
