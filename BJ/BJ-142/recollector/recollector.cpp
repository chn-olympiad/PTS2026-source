#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define fr(i,s,e) for(int i=s;i<=e;i++)
#define dfr(i,s,e) for(int i=s;i>=e;i--)
const ll mod=998244353,N=5010;
inline ll qpow(ll a,ll b){
    ll ans=1;
    while(b){
        if(b&1)ans=(ans*a)%mod;
        a=(a*a)%mod;
        b>>=1;
    }
    return ans;
}
inline ll inv(ll v){return qpow(v,mod-2);}
vector<int> mp[N];
ll mxdep[N],midep[N],sumdep[N],sz[N];
void dfs1(int p,int fa){
    mxdep[p]=1,midep[p]=0x3f3f3f3f,sz[p]=1,sumdep[p]=0;
    for(auto x:mp[p]){
        if(x==fa)continue;
        dfs1(x,p);
        mxdep[p]=max(mxdep[p],mxdep[x]+1);
        midep[p]=min(midep[p],midep[x]+1);
        sumdep[p]+=mxdep[x];
        sz[p]+=sz[x];
    }
    if(midep[p]==0x3f3f3f3f)midep[p]=1;
}
ll ans=0;
ll dp[N][N],iv[N];
void dfs(int p,int fa){
    if(mp[p].size()==0||(mp[p].size()==1&&mp[p][0]==fa)){
        dp[p][1]=1;
        return;
    }
    vector<ll> f,f2;
    vector<vector<int> > g;
    f.resize(sumdep[p]+1),f2.resize(sumdep[p]+1);
    g.resize(mxdep[p]-midep[p]+1);
    fr(i,0,mxdep[p]-midep[p])g[i].resize(sumdep[p]+1);
    ll qmax=0,qmin=0;
    f[0]=1;
    for(auto x:mp[p]){
        if(x==fa)continue;
        dfs(x,p);
        dfr(sum,qmax+mxdep[x],qmin+midep[x]){
            f[sum]=0,f2[sum]=0;
            fr(i,0,mxdep[p]-midep[p]){
                g[i][sum]=0;
                fr(k,midep[x],mxdep[x])
                    if(qmin<=sum-k&&sum-k<=qmax)g[i][sum]=((ll)(g[i][sum])+dp[x][k]*g[i][sum-k]%mod)%mod;
            }
            fr(k,midep[x],mxdep[x])
                if(qmin<=sum-k&&sum-k<=qmax){
                    f[sum]=(f[sum]+f[sum-k]*dp[x][k]%mod)%mod;
                    f2[sum]=(f2[sum]+f2[sum-k]*dp[x][k]%mod)%mod;
                    f2[sum]=(f2[sum]+f[sum-k]*dp[x][k]%mod*(sz[p]-sz[x]-1)%mod*k%mod)%mod;
                    g[k-(midep[p]-1)][sum]=((ll)(g[k-(midep[p]-1)][sum])+f[sum-k]*dp[x][k]%mod*k%mod)%mod;
                }
        }
        qmin+=midep[x],qmax+=mxdep[x];
    }
    fr(sum,qmin,qmax)(ans+=f2[sum]*iv[sum]%mod)%=mod;
    //fr(i,midep[p],mxdep[p])dp[p][i]=0;
    fr(i,midep[p],mxdep[p]){
        fr(sum,qmin,qmax){
            dp[p][i]=(dp[p][i]+g[i-1-(midep[p]-1)][sum]*inv(sum)%mod)%mod;
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    fr(i,1,5000)iv[i]=inv(i);
    int c,T;
    cin >> c >> T;
    while(T--){
        int n;
        cin >> n;
        fr(i,1,n)fr(j,0,n)dp[i][j]=0;
       // memset(dp,0,sizeof dp);
       // memset(dp,0,sizeof dp);
        ans=0;
        fr(i,1,n)mp[i].clear();
        fr(i,1,n-1){
            int u,v;
            cin >> u >> v;
            mp[u].push_back(v),mp[v].push_back(u);
        }
        dfs1(1,1);
        dfs(1,1);
        cout << ans << endl;
    }
    return 0;
}
