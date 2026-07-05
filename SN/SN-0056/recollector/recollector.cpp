// SN-0056 

#include <bits/stdc++.h>
#define int int64_t

const int maxn = 3024;
const int mod = 998244353;

int c, t, n, u, v;
std::vector<int32_t> tree[maxn];

int32_t size[maxn], height[maxn];
int32_t chance[maxn][maxn]; 
// chance[i][j] represents the chance of 
// the length of the down heavy chain of i being j.

int qpow(int base, int expr) {
	if (expr == 0) 
		return 1;
	int son = qpow(base, expr >> 1);
	if (expr & 1) 
		return son * son % mod * base % mod;
	return son * son % mod;
}

void dfs(int u, int from) {
	size[u] = 1;
	height[u] = 1;
	
	for (auto v : tree[u])
		if (v != from) {
			dfs(v, u);
			size[u] += size[v];
			height[u] = std::max(
				height[u], height[v] + 1);
		}
}

int32_t inv[maxn];
int32_t dppre[maxn][maxn];
int32_t dpsuf[maxn][maxn];
int32_t merged[maxn], chosen[maxn];

void addmod(int32_t &u) 
	{ u -= (u >= mod) * mod; }

void main_dfs(int u, int from) {
//	memset(son, 0, sizeof(son));
	int maxsum = 0;
	std::vector<int> son;
	son.push_back(0);
	for (auto v : tree[u])
		if (v != from) {
			main_dfs(v, u);
			son.push_back(v);
			maxsum += height[v];
		}
	int soncnt = son.size() - 1;
		
	if (soncnt == 0) {
		chance[u][1] = 1;
		return;
	}
	
//	std::cerr << "dfs(" << u << "):\n";
//	for (int i = 1; i <= soncnt; i++)
//		std::cerr << son[i] << " \n"[i == soncnt];
		
	for (int j = 0; j <= maxsum; j++) {
		dppre[0][j] = (j == 0);
		dpsuf[soncnt + 1][j] = (j == 0); 
	}
		
	for (int ii = 1; ii <= soncnt; ii++) 
		for (int j = 0; j <= maxsum; j++) {
			int i = son[ii]; 
			dppre[ii][j] = 0;
			for (int k = 0; k <= height[i] && k <= j; k++) {
				dppre[ii][j] += 1ll * chance[i][k] * dppre[ii - 1][j - k] % mod;
				addmod(dppre[ii][j]);				
			}
		}
	
	for (int ii = soncnt; ii >= 1; ii--)
		for (int j = 0; j <= maxsum; j++) {
			int i = son[ii]; 
			dpsuf[ii][j] = 0;
			for (int k = 0; k <= height[i] && k <= j; k++) {
				dpsuf[ii][j] += 1ll * chance[i][k] * dpsuf[ii + 1][j - k] % mod;
				addmod(dpsuf[ii][j]); 
			}
		}
		
//	if (u == 1)
//	for (int i = 1; i <= soncnt; i++)
//		for (int j = 0; j <= maxsum; j++)
//			std::cout << dppre[i][j] << " \n"[j == maxsum];
		
	for (int ii = 1; ii <= soncnt; ii++) {
		int i = son[ii];
		for (int j = 0; j <= maxsum; j++) 
			merged[j] = 0;
		
		for (int j = 0; j <= maxsum; j++) 
			for (int k = 0; k <= j; k++) {
				merged[j] += 1ll * dppre[ii - 1][k] * dpsuf[ii + 1][j - k] % mod;
				addmod(merged[j]);			
			}
			
//		if (u == 1) {
//			std::cout << "merged[]: ";
//			for (int j = 0; j <= maxsum; j++)
//				std::cout << merged[j] << " \n"[j == maxsum];
//		}
			
		for (int j = 1; j <= maxsum; j++) { // the real sum
			for (int k = 1; k <= height[i] && k <= j; k++) {                     
				int c = inv[j] * k % mod * merged[j - k] % mod * chance[i][k] % mod;
//				std::cout << inv[j] << " " << k << " " << merged[j - k] << " " << chance[i][k] << "\n";
				addmod(chosen[i] += c);
				addmod(chance[u][k + 1] += c); 
			}
		}
	}
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	std::cin.tie(nullptr);
	std::cin.sync_with_stdio(false);
	
	for (int i = 1; i < maxn; i++)
		inv[i] = qpow(i, mod - 2);
	
	std::cin >> c >> t;
	
	while (t -- ) {
		std::cin >> n;
		
		for (int i = 1; i <= n; i++)
			tree[i].clear();
		
		memset(chance, 0, sizeof(chance));
		memset(chosen, 0, sizeof(chosen));
		
		for (int i = 1; i < n; i++) {
			std::cin >> u >> v;
			tree[u].push_back(v);
			tree[v].push_back(u);
		}
		
		if (height[1] == n) {
			std::cout << "0\n";
			continue;
		}
		
		dfs(1, -1);
		
		main_dfs(1, -1);
		
//		for (int i = 1; i <= n; i++)
//			for (int j = 0; j <= height[i]; j++)
//				std::cout << "chance[" << i << "][" << j << "]: " << chance[i][j] << ";\n";	
//				
//		for (int i = 1; i <= n; i++)
//			std::cout << "chosen[" << i << "]: " << chosen[i] << ";\n";	
		
		int ans = 0;
		
		for (int i = 2; i <= n; i++)
			ans += (1 - chosen[i]) * 1ll * size[i];
		
		std::cout << (ans % mod + mod) % mod << "\n";
	}
		
	return 0;
}
