#include <bits/stdc++.h>
using namespace std;
vector<int> g[100005];
long long siz[100005];
int s,t,ox,oy,r,n;
int cnt;
// vector<int> lj;
// bool flag=false;
// void dfs1(int u,int fa,int end)
// {
//     lj.push_back(u);
//     if(u==end)
//     {
//         return;
//     }
//     for(int v:g[u])
//     {
//         if(v==fa) continue;
//         if(flag) return;
//         dfs(v,u);
//     }
//     if(flag) return;
//     lj.pop_back();
// }
void dfs(int u,int fa)
{
    if(g[u].size()==1&&g[u][0]==fa) siz[u]=1;
    else siz[u]=0;
    for(int v:g[u])
    {
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v]*2;
    }
}
void baoli()
{
    int m;
    cin>>m;
    while(m--)
    {
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0&&oy==0)
        {
            dfs(s,0);
            int ans=1;
            for(int i=1;i<=n;i++)
            {
                if(siz[i]>siz[t])
                {
                    ans++;
                }
            }
            cout<<(ans<=r)<<'\n';
        }
    }
}
int gen=0;
void solve0()
{
    int m;
    cin>>m;
    while(m--)
    {
        cin>>s>>t>>ox>>oy>>r;
        if(s==gen)
        {
            if(t==gen)
            {
                cout<<1<<'\n';
            }
            else
            {
                if(ox==0&&oy==0)
                {
                    cout<<(r>=2)<<'\n';
                }
                else if(ox==0&&oy==1)
                {
                    cout<<min(2,r)<<'\n';
                }
                else if(ox==1&&oy==0)
                {
                    cout<<min(2,r)<<'\n';
                }
                else
                {
                    if(r==1) cout<<"2\n";
                    else
                    {
                        cout<<"4\n";
                    }
                }
            }
        }
        else
        {
            if(t==gen)
            {
                if(ox==0&&oy==0)
                {
                    cout<<(r>=2)<<'\n';
                }
                else if(ox==0&&oy==1)
                {
                    cout<<min(2,r)<<'\n';
                }
                else if(ox==1&&oy==0)
                {
                    cout<<min(2,r)<<'\n';
                }
                else
                {
                    if(r==1) cout<<"2\n";
                    else
                    {
                        cout<<"4\n";
                    }
                }
            }
            else
            {
                if(ox==0&&oy==0)
                {
                    cout<<(r>2)<<'\n';
                }
                else if(ox==0&&oy==1)
                {
                    cout<<min(3,r)<<'\n';
                }
                else if(ox==1&&oy==0)
                {
                    cout<<min(3,r)<<'\n';
                }
                else
                {
                    if(r==1) cout<<"3\n";
                    else if(r==2) cout<<"7\n";
                    else
                    {
                        cout<<"9\n";
                    }
                }
            }
            
        }
    }
}
int d[1000005];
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
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
        d[u]++;
        d[v]++;
        if(d[u]==n-1)
        {
            gen=u;
        }
        if(d[v]==n-1)
        {
            gen=v;
        }
    }
    if(gen!=0)
    {
        solve0();
    }
    else
    {
        baoli();
    }
}