#include<bits/stdc++.h>
#define int long long 
using namespace std;

static constexpr const int Mod=998244353;
int Pow(int a,int b)
{
    int ans=1;
    while(b)
    {
        if(b&1)
            (ans*=a)%=Mod;
        (a*=a)%=Mod;
        b>>=1;
    }
    return ans;
}
int c,T,n,lenth[5001],siz[5001],dep[5001],f[5001][5001],g[101][1501][101],h[101][1501][101],ttmp[5001][5001],tmp[5001][5001],inv[5001],ans,flag;
vector<int>Map[5001];

void dfs(int u,int fa,int hi)
{
    siz[u]=1;
    dep[u]=0;
    for(int i=0;i<=n;i++)
        f[hi][i]=0;
    g[hi][0][0]=1;
    int sum=0;
    for(int v:Map[u])
        if(v!=fa)
        {
            dfs(v,u,hi+1);
            (sum+=lenth[v])%=Mod;
            for(int i=0;i<=siz[u]+siz[v];i++)
                for(int j=0;j<=max(dep[u],dep[v]);j++)
                    tmp[i][j]=0,
                    ttmp[i][j]=0;
            for(int i=0;i<=siz[u];i++)
                for(int j=0;j<=i&&j<=dep[u];j++)
                    for(int k=0;k<=dep[v];k++)
                        (tmp[i+k][j]+=i*inv[i+k]%Mod*g[hi][i][j]%Mod*f[hi+1][k])%=Mod,
                        (tmp[i+k][k]+=k*inv[i+k]%Mod*g[hi][i][j]%Mod*f[hi+1][k])%=Mod,
                        (ttmp[i+k][j]+=i*inv[i+k]%Mod*f[hi+1][k]%Mod*h[hi][i][j])%=Mod,
                        (ttmp[i+k][k]+=k*inv[i+k]%Mod*g[hi][i][j]%Mod*f[hi+1][k]%Mod*siz[v])%=Mod;
            for(int i=0;i<=siz[u]+siz[v];i++)
                for(int j=0;j<=max(dep[u],dep[v]);j++)
                    g[hi][i][j]=tmp[i][j],
                    h[hi][i][j]=ttmp[i][j];
            siz[u]+=siz[v];
            (ans+=siz[v])%=Mod;
            dep[u]=max(dep[u],dep[v]);
        }
    for(int i=0;i<=siz[u];i++)
        for(int j=0;j<=dep[u];j++)
            (ans+=Mod-h[hi][i][j])%=Mod,
            (f[hi][j+1]+=g[hi][i][j])%=Mod,
            g[hi][i][j]=h[hi][i][j]=0;
    ++dep[u];
}

signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(0);
    cin>>c>>T;
    while(T--)
    {
        cin>>n;
        ans=0;
        flag=1;
        for(int i=1;i<=n;i++)
            inv[i]=Pow(i,Mod-2),
            lenth[i]=0,
            Map[i].clear();
        for(int i=1;i<n;i++)
        {
            int u,v;
            cin>>u>>v;
            flag&=u==i&&v==i+1;
            Map[u].push_back(v);
            Map[v].push_back(u);
        }
        if(flag)
        {
            cout<<"0\n";
            continue;
        }
        dfs(1,0,0);
        cout<<ans<<"\n";
    }
}