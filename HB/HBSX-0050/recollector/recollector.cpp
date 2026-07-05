/*
xi xi
ming nian zai lai haha
*/
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline ll read(){
    ll x = 0,h = 1;
    char ch = getchar();
    while(!(ch=='-'||('0'<=ch&&ch<='9'))) ch = getchar();
    if(ch=='-') h = -1;
    else x = ch-'0';
    ch = getchar();
    while('0'<=ch&&ch<='9'){
        x = x*10+ch-'0';
        ch = getchar();
    }
    return x*h;
}
namespace YYZ{
    const ll mod = 998244353;
    inline ll ksm(ll x,ll k){
        ll res = 1;
        while(k){
            if(k&1) res = res*x%mod;
            x = x*x%mod;
            k>>=1;
        }
        return res;
    }
    inline ll Inv(ll x){return ksm(x,mod-2);}
    const ll N = 5010;
    const ll W = 5000;
    ll n;
    vector<ll> vec[N];
    //E = E(edge is light)*Size[son]
    //
    ll siz[N],hig[N];
    ll dpl[N][N],dpr[N][N];
    void dfs(ll id,ll fa){
        siz[id] = 1,hig[id] = 1;
        for(auto v : vec[id]){
            if(v==fa) continue;
            dfs(v,id);
            siz[id]+=siz[v];
            hig[id] = max(hig[id],hig[v]+1);
        }
    }
    ll dfn[N][N],dp[N][N];
    ll rp[N],ans = 0;
    void solve(ll id,ll fa){
        // printf("debug : %lld\n",id);
        for(auto v : vec[id]){
            if(v==fa) continue;
            solve(v,id);
            dfn[id][++dfn[id][0]] = v;
        }
        // printf("back to %lld\n",id);
        ll cnt = dfn[id][0];
        // memset(dpl,0,sizeof(dpl));
        // memset(dpr,0,sizeof(dpr));
        for(ll i = 0; i <= siz[id]; i++) dpl[0][i] = dpr[cnt+1][i] = dp[id][i] = 0;
        dpl[0][0] = dpr[cnt+1][0] = 1;
        for(ll i = 1; i <= cnt; i++){
            ll x = dfn[id][i];
            //printf("calc dpl[%lld]\n",x);
            for(ll j = siz[id]; j >= 0; j--){
                dpl[i][j] = 0;
                //printf("dpl[%lld]=%lld\n",j,dpl[i][j]);
                for(ll k = j; k >= 0; k--){dpl[i][j] = (dpl[i][j]+dpl[i-1][j-k]*dp[x][k]%mod)%mod;/*printf("k = %lld,%lld*%lld\n",k,dpl[i-1][j-k],dp[x][k]);*/}
                //printf("dpl[%lld]=>%lld\n",j,dpl[i][j]);
            }
        }
        for(ll i = cnt; i >= 1; i--){
            ll x = dfn[id][i];
            for(ll j = siz[id]; j >= 0; j--){
                dpr[i][j] = 0;
                for(ll k = j; k >= 0; k--) dpr[i][j] = (dpr[i][j]+dpr[i+1][j-k]*dp[x][k])%mod;
            }
        }
        for(ll i = 1; i <= cnt; i++){
            for(ll cntl = 0; cntl <= siz[id]; cntl++) for(ll cntr = 0; cntr <= siz[id]; cntr++){
                for(ll r = 0; r < hig[id]; r++){
                    ll thep = dp[dfn[id][i]][r]*dpl[i-1][cntl]%mod*dpr[i+1][cntr]%mod*r%mod*Inv(r+cntl+cntr)%mod;
                    if(thep==0) continue;
                    // if(id==12){
                    //     printf("%lld=>%lld p = %lld\n",dfn[id][i],id,thep);
                    //     printf("cntl = %lld,cntr = %lld,r = %lld\n",cntl,cntr,r);
                    //     printf("thep = %lld*%lld*%lld*(%lld/%lld)\n",dp[dfn[id][i]][r],dpl[i-1][cntl],dpr[i+1][cntr],r,r+cntl+cntr);
                    //     printf("rp[%lld]+=%lld\n",dfn[id][i],thep);
                    // }
                    rp[dfn[id][i]] = (rp[dfn[id][i]]+thep%mod)%mod;
                    dp[id][r+1] = (dp[id][r+1]+thep)%mod;
                }
            }
        }
        if(hig[id]==1) dp[id][1] = 1;
        // if(id!=12&&id!=11&&id!=5) return;
        // printf("curid = %lld\n",id);
        // printf("siz = %lld,hig = %lld\n",siz[id],hig[id]);
        // for(ll i = 0; i <= cnt+1; i++){
        //     printf("dpl[%lld]::",i);
        //     for(ll j = 0; j <= siz[id]; j++) printf("%lld ",dpl[i][j]);
        //     puts("");
        // }
        // for(ll i = 0; i <= cnt+1; i++){
        //     printf("dpr[%lld]::",i);
        //     for(ll j = 0; j <= siz[id]; j++) printf("%lld ",dpr[i][j]);
        //     puts("");
        // }
        // printf("curdp::");
        // for(ll j = 0; j <= hig[id]; j++) printf("%lld ",dp[id][j]);puts("");
        // puts("-----------");

    }
    void CoreCode(){
        n = read();
        for(ll i = 1; i <= n; i++) vec[i].clear(),dfn[i][0] = 0,rp[i] = 0;
        for(ll i = 1; i < n; i++){
            ll u = read(),v = read();
            vec[u].push_back(v);
            vec[v].push_back(u);
        }
        dfs(1,0);
        solve(1,0);
        // puts("done solve");
        ans = 0;
        // for(ll i = 1; i <= n; i++) printf("rp[%lld] = %lld[%lld]\n",i,rp[i],siz[i]);
        for(ll i = 2; i <= n; i++) ans = (ans+(1-rp[i]%mod)*siz[i]%mod)%mod;
        //printf("%lld %lld\n",rp[2],rp[3]);
        // printf("%lld\n",31*Inv(48)%mod);
        // printf("%lld\n",17*Inv(144)%mod);
        // printf("%lld\n",34*Inv(144)%mod);
        printf("%lld\n",(ans%mod+mod)%mod);
        for(ll i = 1; i <= n; i++) for(ll j = 0; j <= siz[i]; j++) dp[i][j] = 0;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ll cid = read(),T = read();
    while(T--) YYZ::CoreCode();
    return 0;
}
