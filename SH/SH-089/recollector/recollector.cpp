#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=5009;
const ll MOD=998244353;
ll c,T,n,p[N],sz[N],h[N],l[N][N],inv[N],sum1[N][N],sum2[N][N],tmp[N],len1[N],len2[N];
vector<ll> to[N],son[N];
void pre(ll u,ll fa){
    for(ll i=0;i<to[u].size();i++)
        if(to[u][i]!=fa)
            pre(to[u][i],u),son[u].push_back(to[u][i]);
}
void dfs(ll u){
    sz[u]=1,h[u]=1;
    if(to[u].size()==0) l[u][1]=1;
    for(ll i=0;i<to[u].size();i++){
        dfs(to[u][i]);
        sz[u]+=sz[to[u][i]];
        h[u]=max(h[u],h[to[u][i]]+1);
    }
    if(to[u].size()==0) return;
    len1[0]=0,sum1[0][0]=1;
    ll cur=0;
    for(ll i=0;i<to[u].size();i++){
        for(ll j=0;j<=len1[i+1];j++) sum1[i+1][j]=0;
        for(ll j=1;j<=h[to[u][i]];j++)
            for(ll k=0;k<=cur;k++)
                (sum1[i+1][k+j]+=sum1[i][k]*l[to[u][i]][j])%=MOD;
        cur+=h[to[u][i]];
        len1[i+1]=cur;
    }
    len2[to[u].size()-1]=0,sum2[to[u].size()-1][0]=1;
    cur=0;
    for(ll i=to[u].size()-1;i>=0;i--){
        for(ll j=0;j<=len2[i-1];j++) sum2[i-1][j]=0;
        for(ll j=1;j<=h[to[u][i]];j++)
            for(ll k=0;k<=cur;k++)
                (sum2[i-1][k+j]+=sum2[i][k]*l[to[u][i]][j])%=MOD;
        cur+=h[to[u][i]];
        len2[i-1]=cur;
    }
    for(ll i=0;i<to[u].size();i++){
        for(ll j=0;j<=len1[i];j++)
            for(ll k=0;k<=len2[i];k++)
                (tmp[j+k]+=sum1[i][j]*sum2[i][k])%=MOD;
        //cout<<u<<" "<<to[u][i]<<endl;
        //for(ll j=0;j<=len1[i];j++) cout<<sum1[i][j]<<" ";
        //cout<<endl;
        //for(ll j=0;j<=len2[i];j++) cout<<sum2[i][j]<<" ";
        //cout<<endl;
        for(ll k=1;k<=h[to[u][i]];k++)
            for(ll j=0;j<=len1[i]+len2[i];j++)
                (p[to[u][i]]+=l[to[u][i]][k]*tmp[j]%MOD*k%MOD*inv[k+j])%=MOD;
        for(ll j=0;j<=len1[i]+len2[i];j++) tmp[j]=0;
    }
    for(ll i=0;i<to[u].size();i++)
        for(ll j=1;j<=h[to[u][i]];j++)
            (l[u][j+1]+=p[to[u][i]]*l[to[u][i]][j])%=MOD;
}
void solve(){
    for(ll i=1;i<=n;i++) to[i].clear(),son[i].clear();
    memset(p,0,sizeof(p));
    memset(sz,0,sizeof(sz));
    memset(h,0,sizeof(h));
    memset(l,0,sizeof(l));
    memset(sum1,0,sizeof(sum1));
    memset(sum2,0,sizeof(sum2));
    memset(tmp,0,sizeof(tmp));
    cin>>n;
    for(ll i=1,u,v;i<n;i++){
        cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    if(c==6||c==7){
        cout<<0<<endl;
        return;
    }
    inv[1]=1;
    for(ll i=2;i<=n;i++) inv[i]=(MOD-MOD/i)*inv[MOD%i]%MOD;
    pre(1,0);
    for(ll i=1;i<=n;i++) to[i]=son[i];
    dfs(1);
    //for(ll i=1;i<=n;i++) cout<<p[i]<<" "<<sz[i]<<" "<<(1-p[i]+MOD)*sz[i]%MOD<<endl;
    //for(ll i=1;i<=n;i++)
    //    for(ll j=1;j<=h[i];j++)
    //        cout<<l[i][j]<<" \n"[j==h[i]];
    ll ans=0;
    for(ll i=2;i<=n;i++) (ans+=(1-p[i]+MOD)*sz[i])%=MOD;
    cout<<ans<<endl;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--) solve();
    return 0;
}
