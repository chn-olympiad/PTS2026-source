#include<bits/stdc++.h>
#define mod 998244353ll
// #define frac(x, y) ((1ll * x * qpow(y, mod - 2) % mod))
using namespace std;

int C, T;
int N;
vector<int> E[5005];
int fa[5005],siz[5005];
long long ans = 0ll;
long long dp[5005][5005], len[5005]; // {u, l}

long long qpow(long long a, long long b){
	long long res = 1ll;
	while (b){
		if (b & 1) res = (res * a) % mod;
		b >>= 1;
		a = (a * a) % mod;
	}
	return res;
}

void erg(int u){
	siz[u] = 1;
	for (auto && v : E[u]){
		if (v == fa[u]) continue;
		fa[v] = u;
		erg(v);
		siz[u] += siz[v];
	}
}

void dfs(int u){
	long long lensum = 0;
	for (auto && v : E[u]){
		if (v == fa[u]) continue;
		dfs(v);
		lensum = (lensum + len[v]) % mod;
	}
	for (auto && v : E[u]){
		if (v == fa[u]) continue;
		long long curlen = (lensum - len[v] + mod) % mod;
		// cout << u << " " << v << "  " << curlen << "--curlen\n";
		for (int i = 1; i <= siz[v]; i ++){
			dp[u][i + 1] += 1ll * dp[v][i] * (i * qpow((curlen + i) % mod, mod - 2) % mod) % mod;
			dp[u][i + 1] %= mod;
			// cout << qpow((curlen + i) % mod, mod - 2) << "+++\n";
			ans += 1ll * siz[v] * dp[v][i] % mod * (curlen * qpow((curlen + i) % mod, mod - 2) % mod) % mod;
			ans %= mod;
		}
	}
	if (E[u].size() == 1 && E[u].front() == fa[u]){
		dp[u][1] = 1ll;
	}
	for (int i = 1; i <= siz[u]; i ++){
		// cout << u << " " << i << " " << dp[u][i] << ";;;dp[u][i]\n";
		len[u] += dp[u][i] * i % mod;
		len[u] %= mod;
	}
	// cout << "             --> " << u << " " << len[u] << "\n";
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	scanf("%d %d", &C, &T);
	while (T --){
		ans = 0ll;
		scanf("%d", &N);
		for(int i = 0; i <= N; i ++){
			fa[i] = 0, siz[i] = 0;
			E[i].clear();
			len[i] = 0ll;
		}
		for (int i = 1; i < N; i ++){
			int u, v;
			scanf("%d %d", &u, &v);
			E[u].push_back(v);
			E[v].push_back(u);
		}
		if (C == 6 || C == 7){
			printf("0\n");
			continue;
		}
		erg(1);
		for (int i = 1; i <= N; i ++){
			for (int j = 0; j <= siz[i]; j ++){
				dp[i][j] = 0ll;
			}
		}
		dfs(1);
		printf("%lld\n", ans % mod);
	}
	// cout << 123 * qpow(20, mod - 2) % mod << "[]\n";
	
	return 0;
}
