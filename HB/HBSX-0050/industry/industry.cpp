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
    inline ll ksm(ll _x,ll _k){
        ll _res = 1;
        while(_k){
            if(_k&1) _res = _res*_x%mod;
            _x = _x*_x%mod;
            _k>>=1;
        }
        return _res;
    }
    const ll N = 500010;
    ll n,Q;
    vector<ll> vec[N];
    void CoreCode(ll TestCaseNumberTag){
        n = read();
        for(ll i = 1; i <= n; i++) vec[i].clear();
        for(ll i = 1; i < n; i++){
            ll u = read(),v = read();
            vec[u].push_back(v),vec[v].push_back(u);
        }
        Q = read();
        while(Q--){
            ll rt = read(),id = read();
            ll ox = read(),oy = read();
            ll currnk = read();
            printf("%lld\n",((ox*id-rt+currnk)%2+2LL)%2);
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ll cid = read(),T = 1;
    while(T--) YYZ::CoreCode(cid);
    return 0;
}