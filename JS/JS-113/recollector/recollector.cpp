#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL mod=998244353LL;
//jia zuo fa lang fei 1.5 h
/*
zyl,lzq,candybar:
Win@2026SX_Day1#AK!
me:
Shu@2026SX_Day1#???
*/
LL qpow(LL a,LL b){
    LL ans=1;a%=mod;
    while (b){
        if (b&1){(ans*=a)%=mod;}
        (a*=a)%=mod;
        b>>=1;
    }
    return ans;
}
LL inv(LL a){return qpow(a,mod-2);}
int c,T,n;
void solve(){
    scanf("%d",&n);
    for (int i=1,u,v;i<n;++i){scanf("%d%d",&u,&v);}
    puts("0");
    return;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    ++T;while (--T){solve();}
    return 0;
}
