#include<bits/stdc++.h>
using namespace std;

int C;
int n;
vector<int> G[100009];
int cnt[100009];
int q,p;
int s,t,ox,oy,r;

int func(int x,int y)
{
    if(x==y)
    {
        return 1;
    }
    if(x==p)
    {
        if(r==1)return 0;
        return 1;
    }
    if(y==p)
    {
        if(r>=2)return 1;
        return 0;
    }
    if(r>=3)return 1;
    return 0;
}

int f[100009][20];
int dep[100009];
void dfs(int fa,int u)
{
    dep[u]=dep[fa]+1;
    f[u][0]=fa;
    for(int i=1;i<20;i++)
    {
        f[u][i]=f[f[u][i-1]][i-1];
    }
    int v;
    for(int i=0;i<G[u].size();i++)
    {
        v=G[u][i];
        if(v==fa)continue;
        dfs(u,v);
    }
    return;
}

int LCA(int u,int v)
{
    int ret=0;
    if(dep[u]<dep[v])swap(u,v);
    for(int i=19;i>=0;i--)
    {
        if(dep[f[u][i]]>=dep[v])u=f[u][i],ret+=(1<<i);
    }
    if(u==v)return ret+1;
    for(int i=19;i>=0;i--)
    {
        if(f[u][i]!=f[v][i])
        {
            u=f[u][i];
            v=f[v][i];
            ret+=(1<<i)+(1<<i);
        }
    }
    return ret+3;
}

int main()
{
    ios::sync_with_stdio(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C;
    cin>>n;
    if(C==1)
    {
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
            cnt[u]++;
            cnt[v]++;
        }
        p=0;
        for(int i=1;i<=n;i++)
        {
            if(cnt[i]>cnt[p])p=i;
        }
        cin>>q;
        while(q--)
        {
            int ans=0;
            vector<int> a,b;
            cin>>s>>t>>ox>>oy>>r;
            if(s==t)
            {
                cout<<1<<endl;
                continue;
            }
            if(ox==0)
            {
                a.push_back(s);
            }
            else
            {
                if(s==p||t==p)
                {
                    a.push_back(p);
                    if(s==p)a.push_back(t);
                    else a.push_back(s);
                }
                else
                {
                    a.push_back(p);
                    a.push_back(s);
                    a.push_back(t);
                }
            }
            if(oy==0)
            {
                b.push_back(t);
            }
            else
            {
                if(s==p||t==p)
                {
                    b.push_back(p);
                    if(s==p)b.push_back(t);
                    else b.push_back(s);
                }
                else
                {
                    b.push_back(p);
                    b.push_back(s);
                    b.push_back(t);
                }
            }
            for(int i=0;i<a.size();i++)
            {
                for(int j=0;j<b.size();j++)
                {
                    ans+=func(a[i],b[j]);
                }
            }

            cout<<ans<<endl;
        }
    }
    else if(C==2)
    {
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(0,1);
        cin>>q;
        while(q--)
        {
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0)
            {
                if(s==t)cout<<1<<endl;
                cout<<0<<endl;
            }
            else if(ox==1&&oy==1)
            {
                cout<<LCA(s,t)<<endl;
            }
            else
            {
                cout<<1<<endl;
            }
        }
    }

    return 0;
}
