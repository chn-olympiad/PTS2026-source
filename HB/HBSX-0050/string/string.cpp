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
inline ll digread(){
    ll x = 0;
    char ch = getchar();
    while(!('0'<=ch&&ch<='9')) ch = getchar();
    x = ch-'0';
    return x;
}
namespace YYZ{
    const ll N = 50010;
    ll n,k;
    ll ds[N],dt[N];
    const ll INF = 1e16;
    ll dp[N],sp[N];
    void CoreCode(ll seednum){
        n = read(),k = read();
        for(ll i = 1; i <= n; i++) ds[i] = digread();
        if(0<=seednum&&seednum<=3){
            for(ll l = n; l <= 15; l++){
                for(ll S = 0; S < (1LL<<l); S++){
                    for(ll i = 1; i <= l; i++) dt[i] = (S>>(l-i)&1);
                    // for(ll i = 1; i <= l; i++) printf("%lld",dt[i]);puts(" chk");
                    bool flag = false;
                    for(ll i = 1; i+n-1 <= l; i++){
                        bool ccb = true;
                        for(ll j = i; j <= i+n-1; j++) ccb&=(ds[j-i+1]==dt[j]);
                        flag|=ccb;
                    }
                    if(!flag) continue;
                    ll cnt = 0;
                    for(ll i = 1; i <= l; i++) for(ll j = i; j <= l; j++){
                        bool cdt = false;
                        for(ll k = i; k <= j; k++){
                            if(k-i+1>n){break;}
                            else if(ds[k-i+1]<dt[k]){break;}
                            else if(ds[k-i+1]>dt[k]){cdt = true;break;}
                            else if(k==j&&k-i+1<n){cdt = true;break;}
                        }
                        cnt+=cdt;
                    }
                    // printf("cnt = %lld\n",cnt);
                    if(cnt==k){
                        for(ll i = 1; i <= l; i++) printf("%lld",dt[i]);
                        puts("");
                        return;
                    }
                }
            }
            puts("Impossible");
        } else if(seednum<=6){
            if(n*(n+1)/2-1>k||n==1) puts("Impossible");
            else if(n*(n+1)/2-1==k){
                for(ll i = 1; i <= n; i++) printf("%lld",ds[i]);
                puts("");
            } else {
                for(ll i = 1; i <= n; i++) dt[i] = ds[i];
                k-=(n*(n+1)/2-1);
                ll cnt = n;
                dp[0] = 0,dp[1] = 1,sp[1] = 1;
                for(ll i = 2; i <= k; i++){
                    dp[i] = INF;
                    ll p = 0;
                    while(p+1<n&&(p+1)*(p+2)/2<=i){
                        p++;
                        ll j = i-p*(p+1)/2;
                        if(dp[i]>p+1+dp[j]){
                            dp[i] = p+1+dp[j];
                            sp[i] = p;
                        }
                    }
                    // printf("sp[%lld] = %lld\n",i,sp[i]);
                }
                ll rs = dp[k]+1,gp = k,rtp = k,tot = 0;
                while(gp>=n-1){
                    gp-=(n-1);
                    tot++;
                    if(tot+1+dp[gp]<rs) rs = tot+1+dp[gp],rtp = gp;
                }
                while(k>rtp) k-=(n-1),dt[++cnt] = 0;
                while(k){
                    // if(k>n*n) 
                    ll x = sp[k];
                    // printf("%lld:%lld\n",k,x);
                    dt[++cnt] = 1;
                    k-=x*(x+1)/2;
                    while(x--) dt[++cnt] = 0;
                }
                // return;
                for(ll i = 1; i <= cnt; i++) printf("%lld",dt[i]);puts("");
            }
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ll cid = read(),T = read();
    while(T--) YYZ::CoreCode(cid);
    return 0;
}
