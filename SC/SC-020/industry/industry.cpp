#include<bits/stdc++.h>
using namespace std;

int c,n,m,dep[100001],rk[2001][2001],h[100001],fa[21][100001];
pair<int,int>a[100001];
vector<int>Map[100001],son[100001],bac[100001];
vector<pair<int,int>>tmp[100001],Vec;
vector<vector<pair<int,int>>>vec;

void dfs(int u,int f)
{
    fa[0][u]=f;
    h[u]=h[f]+1;
    for(int v:Map[u])
        if(v!=f)
            dfs(v,u),
            son[u].push_back(v),
            dep[u]=max(dep[u],dep[v]);
    bac[++dep[u]].push_back(u);
}

int lca(int u,int v)
{
    if(h[u]<h[v])
        swap(u,v);
    int d=h[u]-h[v];
    for(int i=20;~i;i--)
        if((d>>i)&1)
            u=fa[i][u];
    if(u==v)
        return u;
    for(int i=20;~i;i--)
        if(fa[i][u]!=fa[i][v])
            u=fa[i][u],v=fa[i][v];
    return fa[0][u];
}

int dist(int u,int v)
{return h[u]+h[v]-2*h[lca(u,v)];}

void solve(int u)
{
    for(int i=1;i<=n;i++)
        dep[i]=0,
        son[i].clear(),
        bac[i].clear();
    dfs(u,0);
    for(int i=1;i<=n;i++)
    {
        vec.clear();
        int p=bac[i].size();
        vec.resize(p);
        for(int j=0;j<p;j++)
        {
            for(int x:son[bac[i][j]])
                vec[j].push_back(a[x]);
            sort(vec[j].begin(),vec[j].end());
            tmp[bac[i][j]]=vec[j];
        }
        sort(vec.begin(),vec.end());
        vec.erase(unique(vec.begin(),vec.end()),vec.end());
        for(int j:bac[i])
            a[j].first=dep[j],
            a[j].second=lower_bound(vec.begin(),vec.end(),tmp[j])-vec.begin();
    }
    Vec.clear();
    for(int i=1;i<=n;i++)
        Vec.push_back(a[i]);
    sort(Vec.begin(),Vec.end());
    for(int i=1;i<=n;i++)
        rk[u][i]=n-(upper_bound(Vec.begin(),Vec.end(),a[i])-Vec.begin())+1;
}

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>c>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        Map[u].push_back(v);
        Map[v].push_back(u);
    }
    if(c==1)
    {
        int rt=1;
        for(int i=1;i<=n;i++)
            if(Map[i].size()==n-1)
                rt=i;
        cin>>m;
        while(m--)
        {
            int s,t,oa,ob,r;
            cin>>s>>t>>oa>>ob>>r;
            if(s==rt)
            {
                if(t==rt)
                    cout<<(1<=r)<<"\n";
                else
                {
                    if(oa==0)
                    {
                        if(ob==0)
                            cout<<(2<=r)<<"\n";
                        else
                            cout<<(2<=r)+(1<=r)<<"\n";
                    }
                    else
                    {
                        if(ob==0)
                            cout<<(2<=r)+(1<=r)<<"\n";
                        else
                            cout<<(2<=r)+(1<=r)+(2<=r)+(1<=r)<<"\n";
                    }
                }
            }
            else
            {
                if(t==rt)
                {
                    if(oa==0)
                    {
                        if(ob==0)
                            cout<<(2<=r)<<"\n";
                        else
                            cout<<(2<=r)+(1<=r)<<"\n";
                    }
                    else
                    {
                        if(ob==0)
                            cout<<(2<=r)+(1<=r)<<"\n";
                        else
                            cout<<(2<=r)+(1<=r)+(2<=r)+(1<=r)<<"\n";
                    }
                }
                else if(s==t)
                    cout<<(1<=r)<<"\n";
                else
                {
                    if(oa==0)
                    {
                        if(ob==0)
                            cout<<(3<=r)<<"\n";
                        else
                            cout<<(3<=r)+(2<=r)+(1<=r)<<"\n";
                    }
                    else
                    {
                        if(ob==0)
                            cout<<(3<=r)+(2<=r)+(1<=r)<<"\n";
                        else
                            cout<<(3<=r)+(2<=r)+(1<=r)+(1<=r)+(2<=r)+(2<=r)+(3<=r)+(2<=r)+(1<=r)<<"\n";
                    }
                }
            }
        }
        return 0;
    }
    if(c==2)
    {
        dfs(1,0);
        for(int i=1;i<21;i++)
            for(int j=1;j<=n;j++)
                fa[i][j]=fa[i-1][fa[i-1][j]];
        cin>>m;
        while(m--)
        {
            int s,t,oa,ob,r,f;
            cin>>s>>t>>oa>>ob>>r;
            if(!oa&&!ob)
                cout<<(s==t)<<"\n";
            else if(oa&&ob)
                cout<<dist(s,t)+1<<"\n";
            else
                cout<<1<<"\n";
        }
        return 0;
    }
    for(int i=1;i<=n;i++)
        solve(i);
    cin>>m;
    while(m--)
    {
        int s,t,oa,ob,r;
        cin>>s>>t>>oa>>ob>>r;
        cout<<(rk[s][t]<=r)<<"\n";
    }
}