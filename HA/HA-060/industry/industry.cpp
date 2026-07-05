#include<bits/stdc++.h>
using namespace std;
void case1()
{
    int n;
    cin>>n;
    vector<int>deg(n+10);
    for(int i=1,u,v;i<n;++i)
        cin>>u>>v,++deg[u],++deg[v];
    int rt=1;
    for(int i=1;i<=n;++i)
        if(deg[i]>1)
            rt=i;
    cerr<<"rt="<<rt<<endl;
    int m;
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        auto qry=[&](int x,int y)
        {
            if(x==rt)
            {
                if(y==rt)
                    return 1<=r;
                else
                    return 2<=r;
            }
            else
            {
                if(y==rt)
                    return 2<=r;
                else if(x==y)
                    return 1<=r;
                else
                    return 3<=r;
            }
        };
        set<int>X,Y;
        X.insert(s);
        if(ox&&s!=t)
            X.insert(rt),X.insert(t);
        Y.insert(t);
        if(oy&&s!=t)
            Y.insert(rt),Y.insert(s);
        int ans=0;
        for(int x:X)
            for(int y:Y)
                ans+=qry(x,y);
        cout<<ans<<'\n';
    }
}
void case2()
{
    int n;
    cin>>n;
    vector<vector<int> >G(n+10);
    for(int i=1,u,v;i<n;++i)
        cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
    constexpr int LG=17;
    vector<vector<int> >st(LG,vector<int>(n+10));
    vector<int>dfn(n+10),dep(n+10);
    auto dfs=[&,timer=0](auto&&self,int u,int fa)mutable->void
    {
        dfn[u]=++timer;
        st[0][dfn[u]]=fa;
        dep[u]=dep[fa]+1;
        for(int v:G[u])
            if(v!=fa)
                self(self,v,u);
    };
    dfs(dfs,1,0);
    auto better=[&](int u,int v)
    {
        return dfn[u]<dfn[v]?u:v;
    };
    for(int j=1;j<LG;++j)
        for(int i=1;i+(1<<j)-1<=n;++i)
            st[j][i]=better(st[j-1][i],st[j-1][i+(1<<j-1)]);
    auto lca=[&](int u,int v)
    {
        if(u==v)
            return u;
        if((u=dfn[u])>(v=dfn[v]))
            swap(u,v);
        int k=__lg(++v-++u);
        return better(st[k][u],st[k][v-(1<<k)]);
    };
    auto dis=[&](int u,int v)
    {
        return dep[u]+dep[v]-2*dep[lca(u,v)];
    };
    int m;
    cin>>m;
    while(m--)
    {
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(ox&&oy)
            cout<<dis(s,t)+1<<'\n';
        else if(ox||oy)
            cout<<1<<'\n';
        else
            cout<<(s==t)<<'\n';
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int c;
    cin>>c;
    if(c<=1)
        case1();
    else if(c==2)
        case2();
    return 0;
}
