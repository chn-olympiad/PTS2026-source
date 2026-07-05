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
void sol(){ll n,m;cin >> n >> m;vector<ll> a(n + 1),b(m + 1);For(i,1,n) cin >> a[i];
	For(i,1,m) cin >> b[i];if(m ^ 1){cout << "No\n";return;}ll o = 0;For(i,1,n) o ^= a[i];
	if(o == b[1]){cout << "Yes\n";For(i,2,n) cout << "1 ";cout << '\n';return;}cout << "No\n";
}int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	ll c,T;cin >> c >> T;while(T--) sol();return 0;
}
