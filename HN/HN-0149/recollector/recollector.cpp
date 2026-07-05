#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5007, mod = 998244353;
int c, T, n, p[N][N], q[N][N], dp[N][N], C[N], ans, f[N], h[N];
vector<int> s[N], t[N];

void dfs(int x, int fa){
	f[x] = h[x] = 1;
	int jjj = 0;
	for(int i : t[x]){
		if(i == fa) continue;
		s[x].push_back(i); dfs(i, x);
		f[x] += f[i], h[x] = max(h[x], h[i] + 1);
		jjj += h[i];
	}
	if(s[x].empty()) {dp[x][1] = 1; return;}
	for(int i = 0, jj = 0, cch = 0; i < (int)s[x].size(); i++){
		jj += h[s[x][i]], ++cch;
		if(!i){
			for(int j = 0; j <= h[s[x][i]]; j++) p[s[x][i]][j] = dp[s[x][i]][j];
			continue;
		}
		for(int j = cch; j <= jj; j++){
			for(int k = max(1ll, j + h[s[x][i]] - jj); k <= min({j, h[s[x][i]], 1 + j - cch}); k++){	
				(p[s[x][i]][j] += p[s[x][i - 1]][j - k] * dp[s[x][i]][k]) %= mod;
			}
		}
	}
	for(int i = s[x].size() - 1, jj = 0, cch = 0; i >= 0; i--){
		jj += h[s[x][i]], ++cch;
		if(i == (int)s[x].size() - 1){
			for(int j = 0; j <= h[s[x][i]]; j++) q[s[x][i]][j] = dp[s[x][i]][j];
			continue;
		}
		for(int j = cch; j <= jj; j++){
			for(int k = max(1ll, j + h[s[x][i]] - jj); k <= min({j, h[s[x][i]], 1 + j - cch}); k++){	
				(q[s[x][i]][j] += q[s[x][i + 1]][j - k] * dp[s[x][i]][k]) %= mod;
			}
		}
	}
	for(int i = 0, jj = 0; i < (int)s[x].size(); i++){
		int cnt = 0;
		for(int k = s[x].size() - 1; k <= jjj - h[s[x][i]]; k++){
			int sum = 0;
			if(s[x].size() == 1){
				if(k > 0) continue;
				sum = 1;
			}else if(!i) sum = q[s[x][1]][k];
			else if(i == (int)s[x].size() - 1) sum = p[s[x][i - 1]][k];
			else{
				for(int j = 0; j <= min(jj, k); j++){
					int P = p[s[x][i - 1]][j];
					int Q = q[s[x][i + 1]][k - j];
					(sum += P * Q) %= mod;
				}
			}
			for(int j = 1; j <= h[s[x][i]]; j++){
				int z = dp[s[x][i]][j] * sum % mod * j % mod * C[k + j];
				(dp[x][j + 1] += z) %= mod, (cnt += z) %= mod;
			}
		}
		(ans += (1 - cnt + mod) * f[s[x][i]]) %= mod;
		jj += h[s[x][i]];
	}
}

void S(){
	cin >> n;
	for(int i = 1; i <= n; i++) s[i].clear(), t[i].clear();
	for(int i = 1; i < n; i++){
		int u, v; cin >> u >> v;
		t[u].push_back(v); t[v].push_back(u);
	}
	memset(dp, 0, sizeof(dp));
	memset(p, 0, sizeof(p));
	memset(q, 0, sizeof(q));
	ans = 0; dfs(1, 0); cout << ans << '\n';
}

signed main(){
	ios::sync_with_stdio(0), cin.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	C[1] = 1;
	for(int i = 2; i < N; i++) C[i] = C[mod % i] * (mod - mod / i) % mod;
	cin >> c >> T;
	while(T--) S();
	return 0;
}
