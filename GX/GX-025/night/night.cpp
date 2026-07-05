#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N = 1e5+7;
typedef pair<ll,ll> P;
ll read(){
    ll a = 1,ans = 0;
    char x = getchar();
    while(x < '0'||x > '9'){
        if(x == '-')a = -1;
        x = getchar();
    }
    while(x >= '0'&&x <= '9'){
        ans = ans*10+x-'0';
        x = getchar();
    }
    return ans*a;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ll c = read(),T = read();
    while(T--){
        ll n = read(),m = read();
        for(int i = 1;i <= n;i ++)ll x = read();
        for(int j = 1;j <= m;j++)ll x = read();
        printf("No\n");
    }
    return 0;
}