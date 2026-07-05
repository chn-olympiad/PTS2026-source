#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(),x.end()
#define sz(x) ((int)x.size())
#define pb emplace_back
using namespace std;
const int N=5010,mod=998244353;
inline void add(int &x,int y)
{
    x=(x+y>=mod)?x+y-mod:x+y;
}
int f[N][N],n,sz[N];
vector<int> g[N];
int qpow(int a,int b)
{
    int x=1,y=a;
    while(b)
    {
        if(b&1) x=x*1ll*y%mod;
        y=y*1ll*y%mod;
        b>>=1;
    }return x;
}
int c[N],p[N],ans=0,len[N],inv[N];
void init(int n)
{
    inv[1]=1;
    for(int i=2;i<=n;i++) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
}
void dfs(int now,int fa)
{
    len[now]=sz[now]=1;
    if(sz(g[now])==1&&fa)
    {
        f[now][1]=1;
        return;
    }
    for(auto to:g[now])
    {
        if(to==fa) continue;
        dfs(to,now);
        sz[now]+=sz[to];
        len[now]=max(len[now],len[to]+1);
    }
    for(auto to1:g[now])
    {
        if(to1==fa) continue;
        int lens=0;
        memset(c,0,sizeof(c));
        c[0]=1;
        for(auto to:g[now])
        {
            if(to==fa||to==to1) continue;
            for(int i=0;i<=lens+len[to];i++) p[i]=0;
            for(int i=0;i<=lens;i++)
            {
                for(int j=1;j<=len[to];j++)
                {
                    add(p[i+j],1ll*c[i]*f[to][j]%mod);
                }
            }
            lens+=len[to];
            for(int i=0;i<=lens;i++) c[i]=p[i];
        }
        for(int i=1;i<=len[to1];i++)
        {
            for(int j=0;j<=lens;j++)
            {
                add(ans,1ll*f[to1][i]*c[j]%mod*j%mod*inv[i+j]%mod*sz[to1]%mod);
                add(f[now][i+1],1ll*f[to1][i]*c[j]%mod*i%mod*inv[i+j]%mod);
            }
        }
    }
}
int solve()
{
    cin>>n;
    memset(f,0,sizeof(f));
    ans=0;
    for(int i=1;i<=n;i++) g[i].clear();
    int u,v;
    for(int i=1;i<n;i++) cin>>u>>v,g[u].pb(v),g[v].pb(u);
    dfs(1,0);
    return ans;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init(5000);
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--) cout<<solve()<<"\n";
    return 0;
}