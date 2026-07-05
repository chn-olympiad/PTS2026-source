#include<bits/stdc++.h>
using namespace std;
//#define int long long
const int mod=998244353;
int inv[5010];
int n;
vector<int> e[5010],ee[5010];
void ycl(int u,int fa)
{
    e[u].clear();
    for(int v:ee[u])
    {
        if(v==fa) continue;
        ycl(v,u);
        e[u].push_back(v);
    }
}
int siz[5010],ax[5010];
int dp[5010][5010];
int now[5010];
int ans;
void solve(int l,int r,int len,int u)
{
    //cout<<"solve: "<<l<<' '<<r<<' '<<len<<' '<<u<<'\n';
    if(l>r) exit(0);
    if(l==r)
    {
        int v=e[u][l-1];
        /*
        cout<<"v: "<<v<<' '<<len<<'\n';
        for(int i=0; i<=len; ++i) cout<<now[i]<<' ';
        cout<<'\n';
        */
        for(int j=0; j<=len; ++j)
        {
            if(now[j]==0) continue;
            for(int k=0; k<=ax[v]; ++k)
            {
                //cout<<"ans: "<<now[j]<<' '<<dp[v][k]<<' '<<siz[v]<<' '<<k<<' '<<inv[j+k]<<'\n';
                ans=(ans+1ll*now[j]*dp[v][k]%mod*siz[v]%mod*(1-1ll*k*inv[j+k]%mod+mod))%mod;
                //cout<<"ans: "<<ans<<'\n';
                dp[u][k+1]=(dp[u][k+1]+1ll*now[j]*dp[v][k]%mod*k%mod*inv[j+k])%mod;
            }
        }
        return;
    }
    int lst[5010]; memcpy(lst,now,sizeof(now));
    int mid=l+r>>1,gtlen=len;
    for(int i=l; i<=mid; ++i)
    {
        int v=e[u][i-1];
        for(int j=gtlen; j>=0; --j)
        {
            for(int k=ax[v]; k>=1; --k)
            {
                now[j+k]=(now[j+k]+1ll*now[j]*dp[v][k])%mod;
            }
            now[j]=0;
        }
        gtlen+=ax[v];
    }
    solve(mid+1,r,gtlen,u);
    memcpy(now,lst,sizeof(lst)),gtlen=len;
    for(int i=mid+1; i<=r; ++i)
    {
        int v=e[u][i-1];
        for(int j=gtlen; j>=0; --j)
        {
            for(int k=ax[v]; k>=1; --k)
            {
                now[j+k]=(now[j+k]+1ll*now[j]*dp[v][k])%mod;
            }
            now[j]=0;
        }
        gtlen+=ax[v];
    }
    solve(l,mid,gtlen,u);
}
void dfs(int u)
{
    //cout<<"dfs: "<<u<<'\n';
    siz[u]=1,ax[u]=1;
    memset(dp[u],0,sizeof(dp[u]));
    if(e[u].size()==0) return dp[u][1]=1,void();
    for(int v:e[u])
    {
        dfs(v),siz[u]+=siz[v];
        ax[u]=max(ax[u],ax[v]+1);
    }
    memset(now,0,sizeof(now));
    now[0]=1;
    solve(1,e[u].size(),0,u);
    /*
    cout<<"dp: "<<u<<'\n';
    for(int i=0; i<=ax[u]; ++i) cout<<dp[u][i]<<' ';
    cout<<'\n';
    */
}
signed main()
{
    //system("diff recollector6.out recollector6.ans"); return 0;
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1; for(int i=2; i<=5005; ++i) inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
    int testid,t; cin>>testid>>t; while(t--)
    {
        cin>>n;
        for(int i=1; i<=n; ++i) ee[i].clear();
        for(int i=1; i<=n-1; ++i)
        {
            int u,v; cin>>u>>v;
            ee[u].push_back(v),ee[v].push_back(u);
        }
        ycl(1,0);
        ans=0;
        dfs(1);
        cout<<ans<<'\n';
    }
    return 0;
}

