#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=5005,P=998244353;
ll qpow(ll a,ll b){
    ll res=1;
    while(b){
        if(b&1) (res*=a)%=P;
        (a*=a)%=P;b>>=1;
    }
    return res;
}
ll c,t,n,u,v,inv[N],d[N],sz[N],dp[N][N],p[N];
__int128 f[N];ll b[N][N],l[N];
vector<ll> G[N];
void dfs(ll x,ll fa){
    ll fl=0,s=0;sz[x]=d[x]=1;
    for(ll y:G[x]){
        if(y!=fa){
            dfs(y,x);fl=1;
            sz[x]+=sz[y];d[x]=max(d[x],d[y]+1);s+=d[y];
        }
    }
    if(!fl){dp[x][1]=1;b[x][++l[x]]=1;return;}
    for(ll y:G[x]){
        if(y!=fa){
            for(ll i=0;i<=s-d[y];i++) f[i]=0;
            f[0]=1;
            for(ll i:G[x]){
                if(i!=fa&&i!=y){
                    for(ll j=s-d[y];j>=0;j--) f[j]%=P;
                    for(ll j=s-d[y];j>=0;j--){
                        f[j]=0;
                        for(ll id=1;id<=l[i];id++){
                            ll k=b[i][id];
                            if(k<=j)f[j]+=f[j-k]*dp[i][k];
                            else break;
                        }
                    }
                }
            }
            for(ll i=0;i<=d[y];i++){
                for(ll j=0;j<=s-d[y];j++){
                    ll t=f[j]%P*dp[y][i]%P*inv[i+j]%P;
                    (dp[x][i+1]+=t*i)%=P;(p[y]+=t*j)%=P;
                }
            }
        }
    }
    for(ll i=0;i<=d[x];i++){
        if(dp[x][i]) b[x][++l[x]]=i;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    for(ll i=1;i<=5000;i++) inv[i]=qpow(i,P-2);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(ll i=1;i<=n;i++) G[i].clear(),l[i]=0;
        for(ll i=1;i<n;i++){
            cin>>u>>v;
            G[u].push_back(v);G[v].push_back(u);
        }
        memset(dp,0,sizeof(dp));memset(p,0,sizeof(p));
        dfs(1,0);ll ans=0;
        for(ll i=2;i<=n;i++) (ans+=p[i]*sz[i])%=P;
        cout<<ans<<"\n";
    }
    return 0;
}
