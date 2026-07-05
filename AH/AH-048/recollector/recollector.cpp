#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(int)(b);i++)
#define per(i,a,b) for(int i=(a);i>=(int)(b);i--)
#define all(v) v.begin(),v.end()
#define mkp make_pair
#define fi first
#define se second
#define pb emplace_back
#define inf 2e9
#define eps 1e-9
#define ppcnt __builtin_popcountll
#define _ctz __builtin_ctzll
#define lb(x) ((x) & -(x))
using namespace std;
const int N=5010,mod=998244353;
using vii=vector<int>;
void add(int &x,int y){x+=y;if(x>=mod) x-=mod;}
int min(int x,int y){return (x<y)?x:y;}
int max(int x,int y){return (x>y)?x:y;}

int C,T,n,inv[N],sz[N],mx[N],mn[N],ans;
vector<int>G[N],val[N];
int p[N][N],pre[N][N],suf[N][N];
int prel[N],prer[N],sufl[N],sufr[N];
void dfs(int x,int fa)
{
    int R=1;
    sz[x]=1,mx[x]=0,mn[x]=inf;
    vii son;
    for(auto y:G[x])
    {
        if(y==fa) continue;
        son.pb(y);
        dfs(y,x);
        sz[x]+=sz[y];
        mx[x]=max(mx[x],mx[y]); mn[x]=min(mn[x],mn[y]);
        R+=mx[x];
    }
    if(son.empty()) return val[x].pb(1),p[x][1]=1,mx[x]=mn[x]=1,void();
    int m=son.size();
    rep(i,0,m) rep(j,0,R-1) pre[i][j]=suf[i][j]=0;
    rep(i,0,m) prel[i]=prer[i]=sufl[i]=sufr[i]=0;
    pre[0][0]=1;
    int tot=0;
    rep(i,1,m)
    {
        for(auto j:val[son[i-1]])
            rep(k,prel[i-1],min(prer[i-1],R-j-1))
                add(pre[i][j+k],1ll*p[son[i-1]][j]*pre[i-1][k]%mod);
        prel[i]=prel[i-1]+val[son[i-1]][0],prer[i]=prer[i-1]+val[son[i-1]].back();
        prer[i]=min(prer[i],R-1);
    }
    suf[m][0]=1;
    per(i,m-1,0)
    {
        for(auto j:val[son[i]])
            rep(k,sufl[i+1],min(sufr[i+1],R-j-1))
                add(suf[i][j+k],1ll*p[son[i]][j]*suf[i+1][k]%mod);
        sufl[i]=sufl[i+1]+val[son[i]][0],sufr[i]=sufr[i+1]+val[son[i]].back();
        sufr[i]=min(sufr[i],R-1);
    }
    rep(j,0,m-1)
    {
        vii cur(R,0);
        rep(xx,prel[j],prer[j]) rep(yy,sufl[j+1],min(sufr[j+1],R-1-xx)) add(cur[xx+yy],1ll*pre[j][xx]*suf[j+1][yy]%mod);
        int tot=0,smin=inf,smax=0;
        rep(i,0,R-1) if(cur[i]) smin=min(smin,i),smax=max(smax,i);
        for(auto i:val[son[j]])
        {
            int sum=0;
            rep(k,smin,min(smax,R-i-1)) add(sum,1ll*p[son[j]][i]*i%mod*inv[i+k]%mod*cur[k]%mod);
            add(tot,sum); add(p[x][i+1],sum);
        }
        add(ans,1ll*(mod+1-tot)*sz[son[j]]%mod);
    }
    mn[x]++,mx[x]++;
    rep(i,mn[x],mx[x]) if(p[x][i]) val[x].pb(i);
}
void solve()
{
    cin>>n;
    inv[1]=1;
    rep(i,1,n) G[i].clear(),val[i].clear();
    rep(i,2,n)
    {
        inv[i]=(mod-1ll*(mod/i)*inv[mod%i]%mod);
        int u,v;
        cin>>u>>v;
        G[u].pb(v),G[v].pb(u);
    }
    rep(i,1,n) rep(j,0,n) p[i][j]=0;
    ans=0;
    dfs(1,0);
    cout<<ans<<"\n";
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--) solve();
    return 0;
}
