#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<cassert>
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
using namespace std;
typedef long long ll;
const int N = 5010;
const ll mod = 998244353;
ll qpow(ll x, ll y = mod - 2){
	ll ret = 1;
	for(; y; y >>= 1, (x *= x) %= mod) if(y & 1) (ret *= x) %= mod;
	return ret;
}
ll inv[N];

int n, mx[N], sz[N];
vector<int> e[N];
ll f[N][N], g[N], h[N], ans;

void dfs(int x, int fa){
	mx[x] = 1; sz[x] = 1;
	for(int &y : e[x]) if(y ^ fa)
		dfs(y, x), mx[x] = max(mx[x], mx[y]+1), sz[x] += sz[y];
	int sum = 0;
	rep(i, 0, n) g[i] = 0;
	g[0] = 1;
	for(int &y : e[x]) if(y ^ fa){
		rep(i, 0, sum+mx[y]) h[i] = 0;
		rep(i, 0, sum) if(g[i]) rep(j, 1, mx[y]) if(f[y][j])
			(h[i+j] += g[i] * f[y][j]) %= mod;
		sum += mx[y];
		rep(i, 0, sum) g[i] = h[i];
	}
	if(!sum) {f[x][1] = 1; return;}
	for(int &y : e[x]) if(y ^ fa){
		int t = -1;
		rep(i, 0, mx[y]) if(f[y][i]) {t = i; break;}
		assert(~t);
		ll iv = qpow(f[y][t]);
		rep(i, 0, sum-mx[y]){
			h[i] = g[i+t];
			rep(j, t+1, min(mx[y], i+t))
				(h[i] -= h[i+t-j] * f[y][j]) %= mod;
			(h[i] *= iv) %= mod;
		}
		rep(i, 0, mx[y]) if(f[y][i]) rep(j, 0, sum-mx[y]) if(h[j]){
			(f[x][i+1] += f[y][i] * h[j] % mod * i % mod * inv[i+j]) %= mod;
			(ans += f[y][i] * h[j] % mod * j % mod * inv[i+j] % mod * sz[y]) %= mod;
		}
	}
}

void solve(){
	ans = 0;
	scanf("%d", &n);
	rep(i, 1, n) rep(j, 0, n) f[i][j] = 0;
	rep(i, 1, n) e[i].clear();
	rep(i, 1, n-1){
		int x, y; scanf("%d%d", &x, &y);
		e[x].push_back(y), e[y].push_back(x);
	}
	dfs(1, 0);
	// fprintf(stderr, "%lld\n", f[1][3]);
	(ans += mod) %= mod;
	printf("%lld\n", ans);
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	rep(i, 1, N-5) inv[i] = qpow(i);
	int c, T; scanf("%d%d", &c, &T); while(T--) solve();
	return 0;
}
// g++ -std=c++14 -O2 -Wall -Wextra -Wno-unused-result -fsanitize=undefined recollector.cpp -o recollector && ./recollector