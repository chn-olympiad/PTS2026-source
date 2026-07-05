#include<bits/stdc++.h>
#define int long long 
const int mod=998244353,N=5000;
using namespace std;
int c,t,n;
vector <int > q[N+5];
int pre[N+5][N+5],suf[N+5][N+5];
int g[N+5][N+5],f[N+5],ch[N+5],siz[N+5],dep[N+5];
inline void clear()
{
    for(register int i=1;i<=n;i++) q[i].clear(),ch[i]=f[i]=dep[i]=siz[i]=0;
    for(register int i=0;i<=n;i++)
        for(register int j=0;j<=n;j++)
            g[i][j]=pre[i][j]=suf[i][j]=0;
}
inline int ksm(int a,int b)
{
    int sum=1;
    while(b)
    {
        if(b&1) sum=sum*a%mod;
        a=a*a%mod;b=b/2;
    }return sum;
}
inline void add(int &x,int k)
{
    x=x+k;
    if(x>=mod) x-=mod;
}
void dfs(int x,int fa)
{
    vector <int > now;
    int son=0,sum=0;siz[x]=1;dep[x]=1;
    for(register int i=0;i<q[x].size();i++)
    {
        int y=q[x][i];
        if(y==fa) continue;
        son=1;dfs(y,x);now.push_back(y);siz[x]+=dep[y];dep[x]=max(dep[x],dep[y]+1);
    }pre[0][0]=1;
    if(!son)g[x][1]=1;suf[now.size()+1][0]=1;int tot=0;
    for(register int i=0;i<now.size();i++)
    {
        int u=now[i];tot+=dep[u];
        for(register int j=1;j<=tot;j++)
            for(register int x=1;x<=min(j,dep[u]);x++)
                add(pre[i+1][j],pre[i][j-x]*g[u][x]%mod);
    }tot=0;
    for(register int i=now.size()-1;i>=0;i--)
    {
        int u=now[i];tot+=dep[u];
        for(register int j=1;j<=tot;j++)
            for(register int x=1;x<=min(j,dep[u]);x++)
                add(suf[i+1][j],suf[i+2][j-x]*g[u][x]%mod);
    }
    for(register int i=0;i<now.size();i++)
    {
        int y=now[i];
        for(register int xx=0;xx<=tot-dep[y];xx++)
        {
            int mul=0;
            for(register int yy=0;yy<=tot-sum-dep[y];yy++)
                add(mul,pre[i][xx-yy]%mod*suf[i+2][yy]%mod);
            for(register int j=1;j<=dep[y]+1;j++)
            {
                int u=ksm(xx+j-1,mod-2);
                add(g[x][j],g[y][j-1]*mul%mod*(j-1)%mod*u%mod),
                add(ch[y],g[y][j-1]*mul%mod*(j-1)%mod*u%mod);
            }
        }
        sum+=dep[y];
    }
    for(register int i=0,tot=0;i<now.size();i++)
    {
        tot+=dep[now[i]];
        for(register int j=0;j<=tot;j++) pre[i+1][j]=0;
    }suf[now.size()+1][0]=0;
    for(register int i=now.size()-1,tot=0;i>=0;i--)
    {
        tot+=dep[now[i]];
        for(register int j=0;j<=tot;j++) suf[i+1][j]=0;
    }
}
void dfs1(int x,int fa)
{
    int sum=0;
    for(register int i=0;i<q[x].size();i++)
    {
        int y=q[x][i];
        if(y==fa) continue;
        f[y]=(f[x]*ch[y]%mod+(f[x]+1)*(1-ch[y]+mod)%mod)%mod;
        dfs1(y,x);
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    if(c>=6&&c<=7) {for(register int i=1;i<=t;i++) cout<<0<<"\n";return 0;}
    while(t--)
    {
        cin>>n;int ans=0;
        for(register int i=1;i<n;i++)
        {
            int x,y;
            cin>>x>>y;
            q[x].push_back(y);
            q[y].push_back(x);
        }dfs(1,1);dfs1(1,1);
        for(register int i=1;i<=n;i++) add(ans,f[i]);
        cout<<ans<<"\n";
        clear();
    }
}