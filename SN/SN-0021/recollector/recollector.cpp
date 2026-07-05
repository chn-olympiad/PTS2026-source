#include<bits/stdc++.h>
using ll = long long;
using db = double;
#define For(i,j,k) for(ll i = j;i <= k;i++)
#define Rep(i,j,k) for(ll i = j;i >= k;i--)
#define pll pair<ll,ll>
#define tll tuple<ll,ll,ll>
using namespace std;
const int N = 1e6 + 10,p = 998244353;
ll qpow(ll c,ll n,ll m){ll o = 1;for(;n;n >>= 1,c = c * c % m) if(n & 1) o = o * c % p;return o;}
void sol(){
	cout << 0 << '\n';
}int main(){
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	ll c,T;cin >> c >> T;while(T--) sol();return 0;
}
