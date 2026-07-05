#include <bits/stdc++.h>

using namespace std;

const int N = 5050, mod = 998244353;
int n,head[N],cnt,siz[N],f[N][N],ans,id[N],INV[N],g[N],pre[N][N],suf[N][N];
struct E{
    int next,to;
}e[N<<1];
inline void add(int x,int y){e[++cnt]=(E){head[x],y};head[x]=cnt;}
inline void ADD(int &x,int y){x+=y;if(x>=mod)x-=mod;}
inline int qpow(int x,int y)
{
    int res=1;
    while(y)
    {
        if(y&1)res=1ll*res*x%mod;
        x=1ll*x*x%mod;
        y>>=1;
    }
    return res;
}
inline int inv(int x){return qpow(x,mod-2);}
inline void init()
{
    cnt=0;
    ans=0;
    memset(head,0,sizeof(head));
    memset(f,0,sizeof(f));
}
inline void dfs(int now,int father)
{
    siz[now]=1;
    int idx=0;
    for(int i=head[now];i;i=e[i].next)
    {
        if(e[i].to==father)continue;
        dfs(e[i].to,now);
        siz[now]+=siz[e[i].to];
    }
    if(siz[now]==1)
    {
        f[now][1]=1;
        return;
    }
    for(int i=head[now];i;i=e[i].next)
    {
        if(e[i].to==father)continue;
        id[++idx]=e[i].to;
    }
    if(idx==1)
    {
        for(int x=2;x<=siz[now];x++)f[now][x]=f[id[1]][x-1];
        return;
    }
    //vector <int> pre[idx+2],suf[idx+2];
    //for(int i=0;i<=idx;i++)pre[i].resize(siz[now]+2),suf[i].resize(siz[now]+2);
    for(int i=1;i<=idx;i++)for(int j=0;j<=siz[now];j++)pre[i][j]=suf[i][j]=0;
    int tot=0;
    for(int i=1;i<=idx;i++)   // the total length
    {
        if(i==1){for(int j=1;j<=siz[id[i]];j++)pre[i][j]=f[id[i]][j];}
        else
        {
            for(int x=1;x<=tot;x++)
            {
                if(pre[i-1][x]==0)continue;
                for(int y=1;y<=siz[id[i]];y++)
                {
                    ADD(pre[i][x+y],1ll*pre[i-1][x]*f[id[i]][y]%mod);
                }
            }
        }
        tot+=siz[id[i]];
    }
    tot=0;
    for(int i=idx;i>=1;i--)
    {
        if(i==idx){for(int j=1;j<=siz[id[i]];j++)suf[i][j]=f[id[i]][j];}
        else
        {
            for(int x=1;x<=tot;x++)
            {
                if(suf[i+1][x]==0)continue;
                for(int y=1;y<=siz[id[i]];y++)
                {
                    ADD(suf[i][x+y],1ll*suf[i+1][x]*f[id[i]][y]%mod);
                }
            }
        }
        tot+=siz[id[i]];
    }
    int pp=0;
    for(int i=1;i<=idx;i++)
    {
        memset(g,0,sizeof(g));
        if(i==1){for(int x=1;x<=tot-siz[id[i]];x++)g[x]=suf[i+1][x];}
        else if(i==idx){for(int x=1;x<=tot-siz[id[i]];x++)g[x]=pre[i-1][x];}
        else
        {
            for(int x=1;x<=pp;x++)
            {
                if(pre[i-1][x]==0)continue;
                for(int y=1;y<=tot-pp-siz[id[i]];y++)
                {
                    ADD(g[x+y],1ll*pre[i-1][x]*suf[i+1][y]%mod);
                }
            }
        }
        for(int x=1;x<=siz[id[i]];x++)
        {
            if(f[id[i]][x]==0)continue;
            for(int y=1;y<=tot-siz[id[i]];y++)
            {
                ADD(f[now][x+1],1ll*f[id[i]][x]*g[y]%mod*x%mod*INV[x+y]%mod);
                ADD(ans,1ll*f[id[i]][x]*g[y]%mod*x%mod*INV[x+y]%mod*(tot-siz[id[i]])%mod);
            }
        }
        pp+=siz[id[i]];
    }
}
inline void solve()
{
    init();
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;cin>>u>>v;
        add(u,v);add(v,u);
    }
    dfs(1,0);
    cout<<ans<<'\n';
}

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    for(int i=1;i<N;i++)INV[i]=inv(i);
    int c,T;cin>>c>>T;
    while(T--)solve();
    return 0;
}