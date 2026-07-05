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
    const ll N = 510;
    ll n,m,a[N],b[N],gba[3*N];
    void CoreCode(){
        n = read(),m = read();
        for(ll i = 1; i <= n; i++) a[i] = read();
        for(ll i = 1; i <= m; i++) b[i] = read();
        a[0] = 0;
        for(ll i = 1; i <= n; i++) a[0]^=a[i];
        b[0] = 0;
        for(ll i = 1; i <= m; i++) b[0]^=b[i];
        if(a[0]!=b[0]||n<m){
            puts("No");
            return;
        }
        if(n==m){
            bool op = true;
            for(ll i = 1; i <= n; i++) op&=(a[i]==b[i]);
            if(op) puts("Yes\n");
            else puts("No");
            return;
        }
        if(m==1){
            puts("Yes");
            for(ll i = 1; i < n; i++) printf("1 ");
            puts("");
        } else if(n<=16){
            ll op = n-m;
            for(ll S = 0; S < (1LL<<op); S++){
                for(ll i = 1; i <= n; i++) gba[i+n] = a[i];
                ll l = n+1,r = 2*n;
                for(ll i = 0; i < op; i++){
                    ll x = ((S>>i)&1);
                    if(x==0){
                        gba[++r] = (gba[l]^gba[l+1]);
                        l+=2;
                    } else {
                        gba[--l] = (gba[r]^gba[r-1]);
                        r-=2;
                    }
                }
                // printf("%lld %lld %lld\n",S,l,r);
                bool ccb = true;
                for(ll i = l; i <= r; i++) ccb&=(gba[i]==b[i-l+1]);
                if(ccb){
                    puts("Yes");
                    for(ll i = 0; i < op; i++) printf("%lld ",1+((S>>i)&1));
                    puts("");
                    return;
                }
            }
            puts("No");
        } else {

        }
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ll cid = read(),T = read();
    while(T--) YYZ::CoreCode();
    return 0;
}
