#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = 998244353;
int c, T, n, f[5005][5005], g[5005][5005], md[5005], s[5005], t[5005], t2[5005], iv[5005], sz[5005], s2[5005], t3[5005], t4[5005];
vector <int> e[5005];
int qpow(int x, int y){
	if(!y) return 1;
	return qpow(x * x % mod, y >> 1) * (y & 1? x: 1) % mod;
}
void chm(int &x){ if(x >= mod) x -= mod;}
void dfs(int x, int p){
	int sn = 0; md[x] = sz[x] = 1;
	for(int i: e[x]) if(i != p) dfs(i, x), sn++, md[x] = max(md[x], md[i] + 1), sz[x] += sz[i];
	if(md[x] == 1) return f[x][1] = 1, void();
	s[0] = 1;
	int sm = 0;
	for(int i: e[x]) if(i != p){
		for(int j = 0; j <= sm; j++) if(s[j]) for(int k = 1; k <= md[i]; k++) (t[j + k] += s[j] * f[i][k]) %= mod, (t2[j + k] += s[j] * g[i][k] + f[i][k] * s2[j]) %= mod;
		sm += md[i];
		for(int j = 0; j <= sm; j++) s[j] = t[j], t[j] = 0, s2[j] = t2[j], t2[j] = 0;
	}
	for(int i: e[x]) if(i != p){
		for(int j = 1; j <= sm; j++) t3[j] = s[j], t4[j] = s2[j];
		int I = qpow(f[i][md[i]], mod - 2);
		for(int j = sm; j >= md[i]; j--) if(t3[j]){
			int c = t3[j] * I % mod; t[j - md[i]] = c;
			for(int k = j; k > j - md[i]; k--) chm(t3[k] += mod - c * f[i][md[i] - j + k] % mod);
			for(int k = 1; k <= md[i]; k++) chm(t4[j - md[i] + k] += mod - t[j - md[i]] * g[i][k] % mod);
		}
		for(int j = sm; j >= md[i]; j--) if(t4[j]){
			int c = t4[j] * I % mod; t2[j - md[i]] = c;
			for(int k = j; k > j - md[i]; k--) chm(t4[k] += mod - c * f[i][md[i] - j + k] % mod);
		}
		for(int k = 0; k <= sm - md[i]; k++) if(t[k])
			for(int j = 1; j <= md[i]; j++){
				(f[x][j + 1] += j * iv[k + j] % mod * t[k] % mod * f[i][j] % mod) %= mod, 
				(g[x][j + 1] += ((t[k] * (g[i][j] + f[i][j] * (sz[x] - sz[i] - 1) % mod)) + t2[k] * f[i][j]) % mod * j % mod * iv[k + j]) %= mod;
			}
		for(int j = 0; j <= sm; j++) t[j] = t2[j] = 0;
	}
	for(int j = 0; j <= sm; j++) s[j] = s2[j] = 0;
}
signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> T;
	iv[1] = 1;
	for(int i = 2; i <= 5000; i++) iv[i] = iv[mod % i] * (mod - mod / i) % mod;
	while(T--){
		cin >> n;
		for(int i = 1, u, v; i < n; i++) cin >> u >> v, e[u].push_back(v), e[v].push_back(u);
		dfs(1, 0);
		int ans = 0;
		for(int i = 1; i <= n; i++) ans += g[1][i];
		cout << ans % mod << '\n';
		for(int i = 1; i <= n; i++) e[i].clear(), fill(f[i], f[i] + md[i] + 1, 0), fill(g[i], g[i] + md[i] + 1, 0);
	}
	return 0;
}
