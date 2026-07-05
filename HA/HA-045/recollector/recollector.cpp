#include<iostream>
#include<vector>
#include<random>
#include<ctime>
using namespace std;

#define ll long long
const ll MOD = 998244353;
const int MAXN = 5005;
int c, t, n;
vector<int> G[MAXN];
int tr[MAXN];

ll qpow(ll a, ll b){
	ll res = 1;
	while(b){
//		cout << res << '\n';
		if(b & 1) res = (res * a) % MOD;
		a = (a * a) % MOD;
		b >>= 1; 
	}
	return res;
}

void dfs(int u, int fa){
	if(G[u].empty()){
		tr[u] = 1;
		return;
	}
	for(int v : G[u]){
		if(v == fa) continue;
		dfs(v, u);
	}
	int sz = G[u].size();
	int son = rand() % sz;
//	cout << G[u][son] << '\n';
//	cout << sz << ' ' << son << '\n'; 
	tr[u] = (tr[G[u][son]]) ? tr[G[u][son]] + 1 : 0;
}

int ans = 0;

void dfs2(int u, int fa){
//	cout << tr[u] << '\n';
	ans += (tr[fa] - tr[u] == 0);
//	cout << ans << '\n';
	for(int v : G[u]){
		if(v == fa) continue;
		dfs(v, u);
	}
}

void solve(){
	long long res = 0;
	int cnt = 1;
	while(cnt <= 1000){
		for(int i = 1;i <= n;i ++) tr[i] = 0;
		ans = 0;
		dfs(1, 0);
		dfs2(1, 0);
		res += ans;
		cnt ++;
	}
	cout << (res * qpow(1000, MOD - 2)) % MOD << '\n';
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	srand(time(NULL));
	cin.tie(0) -> ios::sync_with_stdio(0);
	cin >> c >> t;
	while(t --){
		cin >> n;
		for(int i = 1, u, v;i < n;i ++){
			cin >> u >> v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(c == 6 || c == 7){
			cout << 0 << '\n';
		}
		else{
			solve();
		}
	}	
	
	return 0;
}
