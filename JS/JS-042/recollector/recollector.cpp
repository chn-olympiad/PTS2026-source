#include<bits/stdc++.h>
using std::pair;
using std::make_pair;
typedef long long ll;
const int maxn=1e9+7;
const ll mod=998244353;
ll T,testCASE,n,x,y,sz[5005],f[5005],pre[5005],suf[5005][5005];
ll dp[5005][5005],ans;
ll inv[5555];
ll quick(ll aa,ll bb){
    if(bb==0)return 1;
    if(bb==1)return aa;
    ll tmp=quick(aa,bb/2),ret=1;
    if(bb&1)ret=aa;
    ret=ret*tmp%mod*tmp%mod;
    return ret;
}
std::vector<ll> v[5555];
void init(){
    for(int i=1;i<=n;i++){
        v[i].clear();
    }
    memset(sz,0,sizeof(sz));
    ans=0;
    memset(dp,0,sizeof(dp));
}
inline void add(ll &xx,ll yy){
    xx+=yy;
    while(xx>=mod)xx-=mod;
}
void dfs(ll k,ll last){
    sz[k]=1;
    bool ok=0;
    for(int i=0;i<(int)v[k].size();i++){
        ll to=v[k][i];
        if(to==last)continue;
        dfs(to,k);
        sz[k]+=sz[to];
        ok=1;
    }
    if(!ok){
        dp[k][1]=1;
        return ;
    }
    memset(f,0,sizeof(f));
    f[0]=1;
    ll sum=0;
    suf[(int)v[k].size()][0]=1;
    for(int i=(int)v[k].size()-1;i>=0;i--){
        ll to=v[k][i];
        if(to==last){
            for(int j=0;j<=sum;j++)suf[i][j]=f[j];
            continue;
        }
        for(ll j=sum;j>=0;j--){
            for(int l=1;l<=sz[to];l++){
                add(f[j+l],f[j]*dp[to][l]%mod);
            }
            f[j]=0;
        }
        sum+=sz[to];
        for(int j=0;j<=sum;j++)suf[i][j]=f[j];
    }
    ll all=0;
    memset(pre,0,sizeof(pre));
    pre[0]=1;
 //   std::cout<<f[0]<<' '<<f[1]<<' '<<f[2]<<' '<<f[3]<<' '<<f[4]<<' '<<f[5]<<' '<<f[6]<<' '<<f[7]<<"\n";
    for(int i=0;i<(int)v[k].size();i++){
        ll to=v[k][i];
        if(to==last)continue;
        sum-=sz[to];
        memset(f,0,sizeof(f));
        for(int j=0;j<=all;j++){
            if(pre[j]==0)continue;
            for(int l=0;l<=sum;l++){
                add(f[j+l],pre[j]*suf[i+1][l]%mod);
            }
        }
        for(int j=0;j<=sz[k]-sz[to]-1;j++){
            if(f[j]==0)continue;
         //   std::cout<<k<<' '<<to<<' '<<j<<' '<<f[j]<<"\n";
            for(int l=1;l<=sz[to];l++){
                ll tmp=f[j]*dp[to][l]%mod*l%mod*inv[l+j]%mod;
            //    std::cout<<"add to ans "<<k<<' '<<to<<' '<<j<<' '<<l<<' '<<tmp<<' '<<sz[k]-sz[to]-1<<' '<<dp[to][l]<<"\n";
                ans=(ans+tmp*(sz[k]-sz[to]-1)%mod)%mod;
                add(dp[k][l+1],tmp);
            }
        }
        for(ll j=all;j>=0;j--){
            for(int l=1;l<=sz[to];l++){
                add(pre[j+l],pre[j]*dp[to][l]%mod);
            }
            pre[j]=0;
        }
        all+=sz[to];
    }
}
void solve(){
    std::cin>>n;
    init();
    for(int i=1;i<n;i++){
        std::cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1,0);
    std::cout<<ans<<"\n";
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    std::cin>>testCASE>>T;
    for(int i=1;i<=5000;i++){
        inv[i]=quick(i,mod-2);
    }
    while(T--){
        solve();
    }
    return 0;
}