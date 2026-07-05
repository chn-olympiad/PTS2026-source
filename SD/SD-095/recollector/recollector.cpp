#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;

long long qp(long long a, int b){
	long long res = 1;
	while(b){
		if(b % 2) res = res * a % mod;
		a = a * a % mod;
		b /= 2;
	}
	return res;
}

bool vis[5005];
int n, maxndep[5005], sz[5005];
vector<int> G[5005], vec[5005], v, V;
long long ans, dp[5005][5005], f[5005], g[5005], inv[5005], sum;

void dfs(int x, int par){
	maxndep[x] = 1;
	sz[x] = 1;
	for(auto it : G[x]){
		if(it == par) continue;
		dfs(it, x);
		maxndep[x] = max(maxndep[x], maxndep[it] + 1);
		sz[x] += sz[it];
	}
	sum += sz[x] - 1;
	if(sz[x] == 1){
		dp[x][1] = 1;
		vec[x].push_back(1);
		return ;
	}
	
	for(int i = 1; i <= n; i++) vis[i] = 0;
	for(auto it : G[x]){
		if(it != par){
			for(auto IT : vec[it]){
				if(!vis[IT + 1]){
					vis[IT + 1] = 1;
					vec[x].push_back(IT + 1);
				}
			}
		}
	}
	
	for(auto it : G[x]){
		if(it == par) continue;
		for(int i = 0; i <= n; i++){
			vis[i] = 0; f[i] = 0;
		}
		f[0] = 1;
		v.clear();
		v.push_back(0);
		
		for(auto IT : G[x]){
			if(IT == it || IT == par) continue;
			V = v;
			for(auto qwq : v) vis[qwq] = 0;
			v.clear();
			
			for(auto qwq : V){
				g[qwq] = f[qwq];
				f[qwq] = 0;
			}
			
			for(int p = 0; p < (int)V.size(); p++){
				int j = V[p];
				for(auto k : vec[IT]){
					(f[j + k] += g[j] * dp[IT][k]) %= mod;
					
					if(!vis[j + k]){
						vis[j + k] = 1;
						v.push_back(j + k);
					}
				}
			}
		}
		
		for(auto k : vec[it]){
			for(auto l : v){
				(dp[x][k + 1] += inv[k + l] * dp[it][k] % mod * f[l] % mod * k) %= mod;
				ans = (ans + inv[k + l] * k % mod * sz[it] % mod * dp[it][k] % mod * f[l]) % mod;
			}
		}
	}
	
//	for(int i = 1; i <= n; i++){
//		if(dp[x][i]){
//			bool flag = 0;
//			for(auto it : vec[x]) if(it == i) flag = 1;
//			if(!flag){
//				cout << "???\n";
//			}
//		}
//	}
}
void solve(){
	cin >> n;
	ans = sum = 0;
	for(int i = 1; i <= n; i++){
		G[i].clear();
		maxndep[i] = 0;
		for(int j = 0; j <= n; j++) dp[i][j] = 0;
		vec[i].clear();
	}
	for(int i = 1; i < n; i++){
		int x, y;
		cin >> x >> y;
		G[x].push_back(y);
		G[y].push_back(x);
	}
	dfs(1, 0);
	cout << (sum + mod - ans) % mod << "\n"; 
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	for(int i = 1; i <= 5000; i++) inv[i] = qp(i, mod - 2);
	
	int c, t;
	cin >> c >> t;
	while(t--) solve();
	return 0;
}
