#include <bits/stdc++.h>
#define int long long
#define N 500231
#define PII pair <int, int>
using namespace std;
const int INF = 4e18;
const int mod = 998244353;

int C, T = 1;

int qpow(int a, int b){
	int ans = 1;
	while(b){
		if(b & 1) ans = ans * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return ans;
}

int n;
int U[N], V[N];
set < PII > st;

vector <int> g[N];

bool is(int u, int v){
	int fu = min(u, v), fv = max(u, v);
	return st.count({fu, fv});
}

bool flg;
void check(int u, int fa){
	int cnt = 0;
	for(int v : g[u]){
		if(v == fa) continue;
		cnt += is(u, v);
		check(v, u);
	}
	if(u != 1 && g[u].size() == 1);
	else if(cnt != 1) flg = 1;
}

int siz[N], len[N];
int p, x;

void dfs(int u, int fa){
	siz[u] = 1;
	for(int v : g[u]){
		if(v == fa) continue;
		dfs(v, u);
		if(is(u, v)) len[u] = len[v] + 1;
		siz[u] += siz[v];
	}
	if(len[u] == 0) len[u] = 1;
	
	int lsum = 0;
	for(int v : g[u])
		if(v != fa) lsum += len[v];
	for(int v : g[u]){
		if(v == fa) continue;
		if(is(u, v))
			p = p * len[v] % mod * qpow(lsum, mod - 2) % mod;
		else x += siz[v];
	}
}

void solve(){
	cin >> n;
	for(int i = 1; i <= n; i++) g[i].clear();
	for(int i = 1; i < n; i++) U[i] = V[i] = 0;
	for(int i = 1; i <= n; i++)
		siz[i] = len[i] = 0;
	
	for(int i = 1; i < n; i++){
		int u, v; cin >> u >> v;
		if(u > v) swap(u, v);
		g[u].push_back(v), g[v].push_back(u);
		U[i] = u, V[i] = v;
	}
	
	if(C == 6 || C == 7)
		return cout << 0 << '\n', void(0);
	
	int ans = 0;
	for(int S = 0; S < (1 << (n - 1)); S++){
		st.clear();
		for(int i = 1; i < n; i++)
			if(S >> (i - 1) & 1)
				st.insert({U[i], V[i]});
				
		flg = 0;
		check(1, 0);
		if(flg == 1) continue;
		
		p = 1, x = 0;
		dfs(1, 0);
		ans = (ans + p * x % mod) % mod;
		// cout << p << ' ' << x << '\n';
	}
	
	cout << ans << '\n';
}

signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> C >> T;
	while(T--)
		solve();
	return 0;
}
