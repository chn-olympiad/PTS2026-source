#include <bits/stdc++.h>
using namespace std;
#define int long long
const int _ = 5010, mod = 998244353;
int ans, x, y, t, n, m, dep[_], mxd[_], to[_ << 1], nxt[_ << 1], h[_], tot, f[_], g[_];
inline long long ksm(long long a, long long b){
	long long as = 1;
	while(b){
		if(b & 1){
			as = as * a % mod;
		}
		b >>= 1;
		a = a * a % mod;
	}
	return as;
}
inline void add(int x, int y){
	to[++ tot] = y;
	nxt[tot] = h[x];
	h[x] = tot;
	return ;
}
inline void dfs(int x, int bfr){
	int cun = 0;
	dep[x] = dep[bfr] + 1;
	mxd[x] = 1;
	for(int i = h[x]; i; i = nxt[i]){
		int y = to[i];
		if(y != bfr){
			dfs(y, x);
			mxd[x] = max(mxd[x], mxd[y] + 1);
			cun += mxd[y];
		}
	}
	for(int i = h[x]; i; i = nxt[i]){
		int y = to[i];
		if(y != bfr){
			f[y] = ksm(cun, mod - 2) * mxd[y] % mod;
			f[y] = (1 - f[y] + mod) % mod;
		}
	}
	return ;
}
inline void suan(int x, int bfr){
	for(int i = h[x]; i; i = nxt[i]){
		int y = to[i];
		if(y != bfr){
			g[y] = (g[x] + f[y]) % mod;
			suan(y, x);
		}
	}
}
signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin. tie(0), cout. tie(0);
cin >> t >> t;
while(t --){
	memset(h, tot = ans = f[1] = g[1] = 0, sizeof(h));
	cin >> n;
	for(int i = 1; i < n; i ++){
		cin >> x >> y;
		add(x, y), add(y, x);
	}
	dfs(1, 0);
	suan(1, 0);
//	cout<<<<ksm(3, mod - 2)*2<<' ';
	for(int i = 1; i <= n; i ++){
		ans = (ans + g[i]) % mod;
	}
	cout << ans << '\n';
}
	return 0;
}
