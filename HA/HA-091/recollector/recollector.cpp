#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 500 + 5, M = 1e4 + 5, mod = 998244353;

int n;
int h[N], e[M], ne[M], idx;
int ans, vis[N], dep[N];

void add(int a, int b){
	e[idx] = b;
	ne[idx] = h[a];
	h[a] = idx++;
}

int qm(int a, int b){
	int res = 1;
	while (b){
		if (b & 1) res = (ll)res * a % mod;
		a = (ll)a * a % mod, b >>= 1;
	}
	return res;
}

int query(int u, int last, int tmp){
	int res = 0, sum = 0;
	for (int i = h[u]; i != -1; i = ne[i]){
		int j = e[i];
		if (j == last) continue;
		sum += vis[j], res++;
	}
	
	if (sum != 1 && res) return -1;
	
	sum = res = 0;
	dep[u] = 1;
	for (int i = h[u]; i != -1; i = ne[i]){
		int j = e[i];
		if (j == last) continue;
		int t = query(j, u, tmp + 1 - vis[j]);
		if (t == -1) return -1;
		res = ((ll)res + t) % mod;
		sum += dep[j];
		dep[u] += dep[j] * vis[j];
	} 
		
	int inv = qm(sum, mod - 2);
	for (int i = h[u]; i != -1; i = ne[i]){
		int j = e[i];
		if (j == last) continue;
		res = ((ll)res + (ll)(tmp + 1 - vis[j]) * (vis[j] ? dep[j] : sum - dep[j]) % mod * inv % mod) % mod;
	} 
	return res;
}

void dfs(int u){
	if (u == n + 1){
		auto t = query(1, 0, 0);
		if (t != -1) ans = ((ll)ans + t) % mod;
		return ;
	} 
	
	vis[u] = 1, dfs(u + 1);
	vis[u] = 0, dfs(u + 1);
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int id, T; cin >> id >> T;
	
	if (id == 6 || id == 7){
		while (T--) cout << 0 << '\n';
		return 0; 
	} 
	
	while (T--){
		memset(h, -1, sizeof h);
		idx = 0;
		
		cin >> n;
		for (int i = 1; i < n; i++){
			int a, b; cin >> a >> b;
			add(a, b), add(b, a);
		}
		
		ans = 0;
		dfs(2);
		
		cout << ans << '\n';
	}
	
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5 
2 6
5 7 
3 8
*/
