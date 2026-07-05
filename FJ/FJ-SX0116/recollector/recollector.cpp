#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5006,mod=998244353;
int sz[N],dp[N][N];
vector<int> e[N];
int f[N],g[N],gailv[N],ni[N],ans[N],fu[N],a[N],h[N][N];
int po(int x,int y)
{
    int ans=1,ji=x;
    for(;y;y/=2,ji=ji*ji%mod) if(y&1) ans=ans*ji%mod;
    return ans;
}
void dfs(int x,int fa)
{
    fu[x]=fa;
    sz[x]=1;
    memset(f,0,sizeof(f));
    vector<int> zhan;
    for(int v:e[x]) if(v!=fa) dfs(v,x),sz[x]+=sz[v],zhan.push_back(v);
    if(zhan.empty())
    {
        dp[x][1]=1;
        return;
    }
    for(int zl:zhan)
    {
        memset(f,0,sizeof(f));
        f[0]=1;
        int tmp=0;
        for(int xx:zhan)
        {
            if(xx==zl) continue;
            for(int i=0;i<=tmp;i++) g[i]=f[i];
            for(int i=0;i<=tmp+sz[xx];i++) f[i]=0;
            for(int i=1;i<=sz[xx];i++)
                for(int j=0;j<=tmp;j++)
                    (f[j+i]+=g[j]*dp[xx][i]%mod)%=mod;
            tmp+=sz[xx];
        }
        for(int i=1;i<=sz[x];i++)
            for(int j=0;j<=tmp;j++)
            {
                int shu=dp[zl][i]*f[j]%mod*i%mod*ni[i+j]%mod;
                (gailv[zl]+=1-shu+mod)%=mod;
                (dp[x][i+1]+=shu)%=mod;
            }
    }
}
void solve()
{
    for(int i=0;i<=5000;i++) e[i].clear();
    memset(sz,0,sizeof(sz));
    memset(dp,0,sizeof(dp));
    memset(gailv,0,sizeof(gailv));

    int n;
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0);
    // for(int i=1;i<=n;i++) cout<<gailv[i]<<' ';
    // cout<<endl;
    int da=0;
    for(int i=1;i<=n;i++)
    {
        int wz=i,tot=0;
        while(wz) a[++tot]=gailv[wz],wz=fu[wz];
        for(int i=0;i<=tot;i++) for(int j=0;j<=tot;j++) h[i][j]=0;
        h[1][0]=(1-a[1]+mod)%mod,h[1][1]=a[1];
        for(int j=2;j<=tot;j++)
            for(int k=0;k<=j;k++)
            {
                if(k>0) (h[j][k]+=h[j-1][k-1]*a[j]%mod)%=mod;
                (h[j][k]+=h[j-1][k]*(1-a[j]+mod)%mod)%=mod;
            }
        for(int j=0;j<=tot;j++)
        {
            //cout<<i<<' '<<j<<' '<<h[tot][j]<<endl;
            (da+=h[tot][j]*j%mod)%=mod;
        }
    }
    cout<<da<<'\n';
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    for(int i=1;i<=5000;i++) ni[i]=po(i,mod-2);
    cout<<ni[3]<<endl;
    int c,t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}