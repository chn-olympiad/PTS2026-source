#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353;
int qP(int a, int b) {
	int base = a, res = 1;
	while (b) {
		if (b & 1) res = res*base%mod;
		base = base*base%mod, b >>= 1;
	}
	return res%mod;
}
struct JZ {
	int to, nxt;
}edge[10005];
int c, t, n, cnt, k;
int head[5005], depp[5005], dep[5005], sum[5005], fth[5005], f[5005], df[5005], dp[5005][5005];
void init() {
	cnt = 0, k = 0;
	memset(head, 0, sizeof head);
	memset(depp, 0, sizeof depp);
	memset(dep, 0, sizeof dep);
	memset(sum, 0, sizeof sum);
	memset(fth, 0, sizeof fth);
	memset(f, 0, sizeof f);
	memset(df, 0, sizeof df);
	memset(dp, 0, sizeof dp);
}
void add(int u, int v) {
	edge[++cnt] = {v, head[u]};
	head[u] = cnt;
}
void dfs(int u, int fa) {
	dep[u] = 1, depp[u] = depp[fa]+1;
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == fa) continue;
		fth[v] = u;
		dfs(v, u);
		dep[u] = max(dep[u], dep[v]+1), sum[u] += dep[v];
	}
}
void solve(int u, int fa) {
	for (int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if (v == fa) continue;
		for (int j = 0; j <= depp[u]-depp[1]; j++) {
			dp[v][j+1] = (dp[v][j+1]+dp[u][j]*df[v]%mod)%mod;
			dp[v][j] = (dp[v][j]+dp[u][j]*f[v]%mod)%mod;
		}
		solve(v, u);
	} 
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> t;
	while (t--) {
		init();
		cin >> n;
		for (int i = 1, u, v; i < n; i++) {
			cin >> u >> v;
			add(u, v), add(v, u);
		}
		dfs(1, 0);
		for (int i = 2; i <= n; i++) {
			f[i] = dep[i]*qP(sum[fth[i]], mod-2)%mod;
			df[i] = (sum[fth[i]]-dep[i])*qP(sum[fth[i]], mod-2)%mod;
//			cout << i << " " << dep[i] << " " << sum[fth[i]] << endl;
		}
		dp[1][0] = 1;
		solve(1, 0);
		int ans = 0;
//		cout << 3*qP(5, mod-2)%mod << endl;
//		for (int i = 1; i <= n; i++) cout << depp[i] << " ";
//		cout << endl;
		for (int i = 2; i <= n; i++) {
			for (int j = 0; j <= depp[i]-depp[1]; j++) ans = (ans+j*dp[i][j]%mod)%mod;
//			cout << endl;
//			cout << ans << endl;
		}
		cout << ans << '\n';
//		cout << 57*qP(10, mod-2)%mod << endl;
	}	
	return 0;
} 
//5
//1 2
//1 3
//2 4
//2 5
