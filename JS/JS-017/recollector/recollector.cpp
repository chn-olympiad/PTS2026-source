#include <bits/stdc++.h>
#define ll long long
using namespace std;

const ll mod=998244353;

ll qkp(ll a,ll k){
    ll ans=1;
    while (k){
        if (k&1)ans*=a,ans%=mod;
        a*=a,a%=mod;
        k>>=1;
    }
    return ans;
}

inline ll read(){
    ll x=0;char c=getchar();
    while (!isdigit(c))c=getchar();
    while (isdigit(c))x=(x<<1)+(x<<3)+(c^48),c=getchar();
    return x;
}

ll n,dp[5005][5005],dep[5005],sz[5005],ans,tmp[5005],f[5005][5005],mx[5005],inv[5005];
ll pre[5005][5005],suf[5005][5005],PRE[5005],SUF[5005];
vector<ll> vct[5005];

void dfs(ll root,ll fa){
    dep[root]=dep[fa]+1;
    ans+=dep[root]-1;
    mx[root]=1;sz[root]=1;
    ll sm=0;
    for (ll j=0;j<=n;j++)f[root][j]=dp[root][j]=pre[root][j]=suf[root][j]=0;
    f[root][0]=1;
    //cout<<"?"<<root<<"\n";
    for (ll i:vct[root]){
        if (i!=fa){
            dfs(i,root);
            sz[root]+=sz[i];
            for (ll j=0;j<=sm+mx[i];j++)tmp[j]=0;
            for (ll j=0;j<=sm;j++){
                for (ll k=1;k<=mx[i];k++){
                    tmp[j+k]+=f[root][j]*dp[i][k]%mod;
                }
            }
            PRE[i]=sm;
            for (ll j=0;j<=sm;j++)pre[i][j]=f[root][j];
            for (ll j=0;j<=sm+mx[i];j++)f[root][j]=tmp[j]%mod;

            sm+=mx[i];
            mx[root]=max(mx[root],mx[i]+1);

        }
    }
    sm=0;
    for (ll j=0;j<=n;j++)f[root][j]=dp[root][j]=0;
    f[root][0]=1;
    for (ll I=vct[root].size()-1;I>=0;I--){
        ll i=vct[root][I];
        if (i!=fa){
            for (ll j=0;j<=sm+mx[i];j++)tmp[j]=0;
            for (ll j=0;j<=sm;j++){
                for (ll k=1;k<=mx[i];k++){
                    tmp[j+k]+=f[root][j]*dp[i][k]%mod;
                }
            }
            SUF[i]=sm;
            for (ll j=0;j<=sm;j++)suf[i][j]=f[root][j];
            for (ll j=0;j<=sm+mx[i];j++)f[root][j]=tmp[j]%mod;

            sm+=mx[i];
        }
    }
    for (ll i:vct[root]){
        if (i!=fa){
            for (ll j=0;j<=sm-mx[i];j++)tmp[j]=0;
            for (ll j=0;j<=sm-mx[i]&&j<=PRE[i];j++){
                for (ll k=0;j+k<=sm-mx[i]&&k<=SUF[i];k++){
                    tmp[j+k]+=pre[i][j]*suf[i][k]%mod;
                }
            }
            for (ll j=0;j<=sm-mx[i];j++)tmp[j]%=mod;
            //cout<<"??"<<root<<","<<i<<":"<<f[root][1]<<" "<<f[root][2]<<"\n";
            for (ll j=1;j<=mx[i];j++){
                ll prob=0;
                for (ll k=0;k<=sm-mx[i];k++){
                    prob+=tmp[k]*dp[i][j]%mod*j%mod*inv[j+k]%mod;
                }
                dp[root][j+1]+=prob;
                dp[root][j+1]%=mod;
                ans-=prob%mod*sz[i]%mod;
                if (ans<0)ans+=mod;
            }
        }
    }
    if (sz[root]==1)dp[root][1]=1;
    /*for (ll j=0;j<=mx[root];j++){
        cout<<"?"<<root<<","<<j<<":"<< dp[root][j]<<"\n";
    }*/
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin.tie(0);cout.tie(0);
    ios::sync_with_stdio(false);
    ll c,t;
    cin >> c >> t;
    for (ll i=1;i<=5000;i++)inv[i]=qkp(i,mod-2);
    while (t--){
        cin >> n;
        for (ll i=1;i<=n-1;i++){
            ll u,v;
            cin >> u >> v;
            vct[u].push_back(v);
            vct[v].push_back(u);
        }
        ans=0;
        dfs(1,0);
        cout<< ans<<"\n";
        for (ll i=1;i<=n;i++)vct[i].clear();
    }
    return 0;
}

/*
0 1
5
1 2
1 3
2 4
2 5

8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
