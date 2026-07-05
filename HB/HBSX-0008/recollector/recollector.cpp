#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=5010;
const ll mod=998244353;
ll ksm(ll x,ll y){
    ll ans=1;
    while(y){
        if(y&1) ans=ans*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return ans;
}
ll n;
ll inv[N];
vector<ll> e[N];
ll len[N],we[N],siz[N];
ll dp[N][N],gs[N][N],tmp[N],ans,p[N];
void init(ll x,ll fr){
    we[x]=0; siz[x]=1;
    for(ll &nxt:e[x]){
        if(nxt==fr) continue;
        init(nxt,x);
        if(len[we[x]]<len[nxt]){
            we[x]=nxt;
        }
        siz[x]+=siz[nxt];
    }
    len[x]=len[we[x]]+1;
}
void dfs(ll x,ll fr){
    for(ll i=0;i<=n;i++){
        dp[x][i]=gs[x][i]=0;
    }
    if(!we[x]){
        dp[x][1]=1;
        // cout<<"nd "<<x<<endl;
        // for(ll i=1;i<=len[x];i++){
        //     cout<<dp[x][i]<<' ';
        // }
        // cout<<endl;
        return;
    }
    dfs(we[x],x);
    for(ll i=1;i<=len[we[x]];i++){
        gs[x][i]=dp[we[x]][i];
    }
    ll tt=len[we[x]];
    p[we[x]]=1;
    for(ll &nxt:e[x]){
        if(nxt==fr) continue;
        if(nxt==we[x]) continue;
        dfs(nxt,x);
        for(ll i=0;i<=tt;i++){
            tmp[i]=gs[x][i];
            gs[x][i]=0;
        }
        for(ll i=1;i<=len[nxt];i++){
            for(ll j=0;j<=tt;j++){
                gs[x][i+j]=(gs[x][i+j]+dp[nxt][i]*tmp[j])%mod;
            }
        }
        tt+=len[nxt];
    }
    // cout<<"gs"<<x<<' '<<tt<<endl;
    // for(ll i=0;i<=tt;i++){
    //     cout<<gs[x][i]<<' ';
    // }
    // cout<<endl;
    for(ll &nxt:e[x]){
        if(nxt==fr) continue;
        // cout<<"inside:"<<x<<"->"<<nxt<<endl;
        for(ll i=0;i<=tt;i++){
            tmp[i]=gs[x][i];
            gs[x][i]=0;
        }
        tt-=len[nxt];
        ll iv=ksm(dp[nxt][len[nxt]],mod-2);
        for(ll i=tt;i>=0;i--){
            gs[x][i]=tmp[i+len[nxt]]*iv%mod;
            for(ll j=len[nxt];j>=1;j--){
                tmp[i+j]=((tmp[i+j]-gs[x][i]*dp[nxt][j])%mod+mod)%mod;
            }
        }
        p[nxt]=0;
        for(ll i=1;i<=len[nxt];i++){
            for(ll j=0;j<=tt;j++){
                ll g=inv[i+j]*i%mod*dp[nxt][i]%mod*gs[x][j]%mod;
                p[nxt]=(p[nxt]+g)%mod;
                dp[x][i+1]=(dp[x][i+1]+g)%mod;
            }
        }
        for(ll i=0;i<=tt;i++){
            tmp[i]=gs[x][i];
            gs[x][i]=0;
        }
        for(ll i=1;i<=len[nxt];i++){
            for(ll j=0;j<=tt;j++){
                gs[x][i+j]=(gs[x][i+j]+dp[nxt][i]*tmp[j])%mod;
            }
        }
        tt+=len[nxt];
    }
    // cout<<"nd "<<x<<endl;
    // for(ll i=1;i<=len[x];i++){
    //     cout<<dp[x][i]<<' ';
    // }
    // cout<<endl;
}
// ll lasttime;
void Main(){
    cin>>n;
    // cerr<<"n="<<n<<endl;
    for(ll i=1;i<=n;i++){
        e[i].clear();
        inv[i]=ksm(i,mod-2);
    }
    for(ll i=1;i<n;i++){
        ll u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    init(1,0);
    // cerr<<"dep="<<len[1]<<endl;
    dfs(1,0);
    ans=0;
    for(ll i=2;i<=n;i++){
        ans=((ans+(1-p[i])*siz[i])%mod+mod)%mod;
    }
    ans=(ans%mod+mod)%mod;
    cout<<ans<<'\n';
    // cerr<<"time="<<(clock()-lasttime)*5<<endl;
    // lasttime=clock();
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin.tie(0); cout.tie(0); ios::sync_with_stdio(0);
    ll C,T; cin>>C>>T;
    for(ll TT=1;TT<=T;TT++){
        Main();
    }
    return 0;
}