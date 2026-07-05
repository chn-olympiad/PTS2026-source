#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+5;
int c,in[maxn],f[maxn][32],n,dep[maxn],loog[maxn];
vector<int>vt[maxn];
void dfs(int x,int fa)
{
    f[x][0]=fa;
    for(int i=1;i<=30;i++)
        f[x][i]=f[f[x][i-1]][i-1];
    dep[x]=dep[fa]+1;
    for(int v:vt[x])
    {
        if(v!=fa)
        dfs(v,x);
    }
}
int lca(int x,int y)
{
    if(dep[x]<dep[y])
        swap(x,y);
    while(dep[x]>dep[y])
    {
        x=f[x][loog[dep[x]-dep[y]]];
    }
    if(x==y)
        return x;
    for(int i=30;i>=0;i--)
        if(f[x][i]!=f[y][i])
        {
            x=f[x][i];
            y=f[y][i];
        }
    return f[x][0];
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;
    if(c==1)
    {
        int n,x;
        cin>>n;
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            in[u]++;
            in[v]++;
        }
        for(int i=1;i<=n;i++)
        {
            if(in[i]==n-1)
            {
                x=i;
            }
        }
        int m;
        cin>>m;
        while(m--)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(s==t)
                {
                     if(r>=1)
                                cout<<1<<"\n";
                            else
                                cout<<0<<"\n";
                    continue;
                }
            if(ox==0&&oy==0)
            {
                if(s!=x&&t!=x)
                {
                    if(r>=3)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }else
                {
                    if(s==x)
                    {
                        if(t==x)
                        {
                            if(r>=1)
                                cout<<1<<"\n";
                            else
                                cout<<0<<"\n";
                        }else
                        {
                            if(r>=2)
                            {
                                cout<<1<<"\n";
                            }else
                            cout<<0<<"\n";
                        }
                    }else
                    {
                        if(t==x)
                        {
                            if(r>=2)
                            {
                                cout<<1<<"\n";
                            }else
                            {
                                cout<<0<<"\n";
                            }
                        }
                    }
                }
            }else
            if(ox==0&&oy==1)
            {
                if(s!=x&&t!=x)
                {
                    if(r>=3)
                    {
                        cout<<3<<"\n";
                    }else
                    {
                        cout<<r<<"\n";
                    }
                }else
                if(s==x)
                {
                    cout<<min(r,2)<<"\n";
                }else
                {
                    cout<<min(r,2)<<"\n";
                }
            }else
            if(ox==1&&oy==0)
            {
                if(s!=x&&t!=x)
                {
                    if(r>=3)
                    {
                        cout<<3<<"\n";
                    }else
                    {
                        cout<<r<<"\n";
                    }
                }else
                if(s==x)
                {
                    cout<<min(r,2)<<"\n";
                }else
                {
                    cout<<min(r,2)<<"\n";
                }
            }else
            {
                if(s!=x&&t!=x)
                {
                    if(r>=3)
                    {
                        cout<<9<<"\n";
                    }else
                    if(r==2)
                    {
                        cout<<7<<"\n";
                    }else
                        cout<<3<<"\n";
                }else
                {
                    if(r>=2)
                        cout<<4<<"\n";
                    else
                        cout<<2<<"\n";
                }
            }
        }
        return 0;
    } 
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        vt[u].push_back(v);
        vt[v].push_back(u);
    }
    if(c==2)
    {
       for(int i=1;i<=n;i++)
            loog[i]=loog[i-1]+(1<<loog[i-1]+1==i);
        dfs(1,0);
         int m;
        cin>>m;
        while(m--)
        {
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            int l=lca(s,t);
            if(ox==1&&oy==1)
            {
                cout<<dep[s]+dep[t]-2*dep[l]+1<<"\n";
            }else
            {
                if(ox==0&&oy==1)
                {
                    cout<<1<<"\n";
                }else
                if(ox==1&&oy==0)
                {
                    cout<<1<<"\n";
                }else
                {
                    if(s==t)
                        cout<<1<<"\n";
                    else
                        cout<<0<<"\n";
                }
            }
        }
    }
}