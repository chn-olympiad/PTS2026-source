// ßÀßÀßÀ 
#include <bits/stdc++.h>
typedef long long ll;
int T = 1, c;
namespace cjdst{
	const int N = 5000;
	std::vector <int> v[N + 5];
	const ll mod = 998244353;
	ll ksm(ll n, ll m){
		ll ans = 1;
		while(m){
			if(m & 1) ans = ans * n % mod;
			n = n * n % mod, m >>= 1;
		}
		return ans;
	}
	void solve(){
		int n;
		std::cin >> n;
		for(int i = 1; i < n; i++){
			int x, y;
			std::cin >> x >> y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		
		for(int i = 1; i <= n; i++){
			v[i].clear();
		}
	}
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	std::ios::sync_with_stdio(0);
	std::cin.tie(0);
	std::cout.tie(0);
	std::cin >> c >> T;
	for(int _ = 1; _ <= T; _++){
		cjdst::solve();
	}

	return 0;
}

