#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
const int N=5010;
vector<int> a[N];
int ans=0;
int f[N][N],g[N];
int siz[N],h[N];
inline void add(int &x,int y){x=x+y>=mod?x+y-mod:x+y;}
int inv[N];
int ksm(int a,int b)
{
    int ans=1;
    while(b)
    {
        if(b&1) ans=ans*a%mod;
        a=a*a%mod,b>>=1;
    }
    return ans;
}
void dfs(int x,int fa)
{
    siz[x]=1,h[x]=1e9;
    int son=0;
    for(int to:a[x])
    {
        if(to==fa) continue;
        dfs(to,x),son+=h[to],h[x]=min(h[x],h[to]+1);
    }
    if(!son)
    {
        f[x][1]=1,h[x]=1;
        return ;
    }
    memset(g,0,sizeof(g)),g[0]=1;
    for(int to:a[x])
    {
        if(to==fa) continue;
        for(int i=siz[x];i>=0;i--)
        {
            int tmp=g[i];g[i]=0;
            for(int j=0;j+h[to]<=siz[to];j++)
                add(g[i+j],tmp*f[to][j+h[to]]%mod);
        }
        siz[x]+=siz[to];
    }
    for(int to:a[x])
    {
        if(to==fa) continue;
        int now=siz[x]-siz[to],Inv=ksm(f[to][h[to]],mod-2);
        for(int i=0;i<=siz[x];i++)
        {
            for(int j=max(1ll,i-now);j<=min(siz[to]-h[to],i);j++)
                add(g[i],mod-g[i-j]*(f[to][j+h[to]])%mod);
            g[i]=g[i]*Inv%mod;
        }
        for(int j=1;j<=siz[to];j++)
        {
            int sum=0;
            for(int i=0;i<=now;i++)
                add(sum,g[i]*inv[i+j+son-h[to]]%mod);
            add(f[x][j+1],sum*f[to][j]%mod*j%mod);
        }
        for(int i=0;i<=now;i++)
        {
            int sum=0;
            for(int j=1;j<=siz[to];j++) 
                add(sum,f[to][j]*inv[i+j+son-h[to]]%mod);
            add(ans,sum*g[i]%mod*(i+son-h[to])%mod*siz[to]%mod);
        }
        for(int i=now;i>=0;i--)
        {
            int tmp=g[i];g[i]=0;
            for(int j=0;j+h[to]<=siz[to];j++)
                add(g[i+j],tmp*f[to][j+h[to]]%mod);
        }
    }
}
void run()
{
    memset(f,0,sizeof(f));
    int n;
    cin>>n;
    inv[1]=1;
    for(int i=2;i<=n;i++) inv[i]=mod-mod/i*inv[mod%i]%mod;
    for(int i=1;i<=n;i++) a[i].clear();
    for(int i=1;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        a[x].emplace_back(y);
        a[y].emplace_back(x);
    }
    ans=0,dfs(1,0),cout<<ans<<'\n';
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) run();
    return 0;
}