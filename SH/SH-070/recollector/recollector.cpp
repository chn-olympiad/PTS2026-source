#include<bits/stdc++.h>
typedef long long ll;
#define N 100
#define mod 998244353
using namespace std;
ll inv(ll a){
    ll b = mod-2,ans = 1;
    while(b){
        if(b&1) ans = ans*a%mod;
        a = a*a%mod;
        b >>= 1;
    }
    return ans;
}
ll n;
ll q1[N][N][N],q2[N][N][N],p[N][N],f[N][2][N];
ll uq1[N][N],dq1[N][N],up[N],dp[N];
ll uq2[N][N],dq2[N][N],q3[N][N];
vector<ll> e[N];
void dfs1(ll u,ll fa){
    ll son = 0;
    q1[u][0][0] = 1;
    //cout<<u<<' '<<fa<<'\n';
    //cout<<'\n';
    for(int i = 0;i < e[u].size();i++){
        int v = e[u][i];
        if(v==fa) continue;
        dfs1(v,u);
        son++;
        //cout<<'v'<<u<<' '<<v<<'\n';
        for(int k = dp[v];k <= up[v];k++){
            for(int k1 = dq1[u][son-1];k1 <= uq1[u][son-1];k1++){
                q1[u][son][k+k1] += q1[u][son-1][k1]*p[v][k]%mod;
            }
        }
        dq1[u][son] = dp[v]+dq1[u][son-1];
        uq1[u][son] = up[v]+uq1[u][son-1];
        for(int k1 = dq1[u][son];k1 <= uq1[u][son];k1++){
            q1[u][son][k1] = q1[u][son][k1]%mod;
        }
    }

    q2[son+1][0][0] = 1;
    int ss = son;
    for(int i = e[u].size()-1;i >= 0;--i){
        int v = e[u][i];
        if(v==fa) continue;

        //cout<<'v'<<u<<' '<<v<<'\n';
        for(int k = dp[v];k <= up[v];k++){
            for(int k1 = dq2[u][ss+1];k1 <= uq2[u][ss+1];k1++){
                q2[u][ss][k+k1] += q2[u][ss+1][k1]*p[v][k]%mod;
            }
        }
        dq2[u][ss] = dp[v]+dq2[u][ss-1];
        uq2[u][ss] = up[v]+uq2[u][ss-1];
        for(int k1 = dq2[u][ss];k1 <= uq2[u][ss];k1++){
            q2[u][ss][k1] = q2[u][ss][k1]%mod;
        }
        ss--;
    }
    if(son!=0) dp[u] = 1e15;
    else{
        dp[u] = up[u] = 1;
        p[u][1] = 1;
    }
    for(auto v : e[u]){
        if(v==fa) continue;
        for(int k = dp[v];k <= up[v];k++){
            for(int k1 = dq[u];k1 <= uq[u];k1++){
                p[u][k+1] += k*inv(k1)%mod*p[v][k]%mod*q[u][0][k1]%mod;
            }
            p[u][k+1] %= mod;
        }
        dp[u] = min(dp[u],dp[v]+1);
        up[u] = max(up[u],up[v]+1);
    }
}
void dfs_clear1(ll u,ll fa){
    ll son = 0;
    q[u][0][0] = 1;
    dp[u] = up[u] = 0;
    dq[u] = uq[u] = 0;
    for(auto v : e[u]){
        if(v==fa) continue;
        dfs_clear1(v,u);
        son++;
        for(int k = dp[v];k <= up[v];k++){
            for(int k1 = dq[u];k1 <= uq[u];k1++){
                q[u][1][k+k1] = 0;
            }
        }
        dq[u] += dp[v];
        uq[u] += up[v];
        for(int k1 = dq[u];k1 <= uq[u];k1++){
            q[u][0][k1] = 0;
            q[u][1][k1] = 0;
        }
    }
    if(son!=0) dp[u] = 1e15;
    else{
        dp[u] = up[u] = 1;
        p[u][1] = 0;
    }
    for(auto v : e[u]){
        if(v==fa) continue;
        for(int k = dp[v];k <= up[v];k++){
            p[u][k+1] = 0;
        }
        dp[u] = min(dp[u],dp[v]+1);
        up[u] = max(up[u],up[v]+1);
    }
}
int main(){
    //freopen("recollector.in","r",stdin);
    //freopen("recollector.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(ll i = 1;i < n;++i){
            ll u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs1(1,0);
        for(ll i = 1;i <= n;++i){
            cout<<dp[i]<<' '<<up[i]<<' '<<dq[i]<<' '<<uq[i]<<'\n';
            for(ll j = dp[i];j <= up[i];j++){
                cout<<p[i][j]<<' ';
            }
            cout<<'\n';
            for(ll j = dq[i];j <= uq[i];j++){
                cout<<q[i][0][j]<<' ';
            }
            cout<<'\n';
            cout<<'\n';
        }
        dfs_clear1(1,0);
        for(ll i = 1;i <= n;++i){
            dp[i] = dq[i] = up[i] = uq[i] = 0;
            e[i].clear();
        }
    }
    cout<<1*inv(2)%mod<<'\n';
    cout<<3*inv(10)%mod<<'\n';

    return 0;
}
