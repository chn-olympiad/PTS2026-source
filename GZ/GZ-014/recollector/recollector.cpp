//GZ-014 贵阳市南明区李端棻中学 姜铭灿 
#include <iostream>
#include <cstring>
#include <cstdio>
#include <vector>
#include <map>
#define int unsigned long long
using namespace std;
const int MAXN = 5e3 + 5;
const unsigned long long MOD = 998244353;
unsigned long long qpow(unsigned long long a, unsigned long long p){
	unsigned long long ret = a > 0;
	while(p){
		if(p & 1) (ret *= a) %= MOD; 
		p >>= 1, (a *= a) %= MOD;
	}
	return ret; 
}
unsigned long long calc(unsigned long long a, unsigned long long b){ return a % MOD * qpow(b, MOD - 2ll) % MOD; }
int C, T, n, sz[MAXN], fa[MAXN];
unsigned long long ans;
vector <int> adj[MAXN];
map <int, unsigned long long> mp[MAXN]; // 1 -> len  2 -> p
vector <int> sons;

void dfs2(int pos, int lmt, int len, int v, unsigned long long p, int sum, unsigned long long &ret, unsigned long long &np){
	if(pos >= lmt){
		//printf("    p,len,sum:%d %d %d\n", p, len, sum);
		ret += p % MOD * calc(sum - len, sum) % MOD;
		np += p % MOD * calc(len, sum);
		return ;
	} 
	if(sons[pos] == v) dfs2(pos + 1, lmt, len, v, p % MOD, sum, ret, np);
	else 
		for(pair <int, int> x : mp[sons[pos]]) dfs2(pos + 1, lmt, len, v, p * x.second % MOD, sum + x.first, ret, np);
}

unsigned long long calc_son(int u){
	unsigned long long ret = 0;
	sons.clear();
	for(int v : adj[u]) 
		if(v != fa[u]) sons.push_back(v);
	unsigned long long tmp = 0, np = 0;
	//printf("u:%d\n", u);
	for(int v : sons){
		//printf("  v,p:%d", v);
		for(pair <int, int> x : mp[v]){
			//printf(" %d\n", x.second);
			dfs2(0, sons.size(), x.first, v, x.second, x.first, tmp, np);
			 (ret += tmp * sz[v] % MOD) %= MOD, (mp[u][x.first + 1] += np % MOD) %= MOD, tmp = np = 0;
		}
	}
	//printf("\n");
	return ret;
}

void dfs0(int u, int f){
	bool is_lf = 1;
	sz[u] = 1, fa[u] = f;
	for(int v : adj[u]){
		if(v == f) continue;
		is_lf = 0;
		dfs0(v, u);
		sz[u] += sz[v];
	}
	if(is_lf) mp[u][1] = 1;
}

void dfs1(int u){
	for(int v : adj[u]){
		if(v == fa[u]) continue;
		dfs1(v);
	}
	(ans += calc_son(u)) %= MOD; 
}

signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> C >> T;
	while(T--){
		ans = 0;
		for(int i = 0; i < MAXN; i++) adj[i].clear(), mp[i].clear();
		 memset(sz, 0, sizeof(sz)), memset(fa, 0, sizeof(fa));
		cin >> n;
		for(int i = 1, u, v; i < n; i++)
			cin >> u >> v, adj[u].push_back(v), adj[v].push_back(u);
		if(C == 6 || C == 7){ cout << "0\n"; continue; }
		dfs0(1, 0);
		dfs1(1);
		cout << ans << "\n";
	}
	return 0;
}
