#include<iostream>
#include<algorithm>
#include<vector>
#include<cstring>
using namespace std;
const int N = 5010;
typedef long long ll;
typedef pair<ll, ll> pii;
const ll mod = 998244353;
int c, t, n;
int siz[N];
pii ee[N];
vector<int> g[N];
pii operator+ (pii x, pii y){
	ll tmp = x.second;
	x.first = x.first * y.second % mod;
	x.second = x.second * y.second % mod;
	y.first = y.first * tmp % mod;
	x.first = (x.first + y.first) % mod;
	return x;
}
pii operator* (pii x, ll y){
	x.first = x.first * y % mod;
	return x;
}
ll qpow(ll x, ll y){
	ll tot = 1, now = x;
	while(y){
		if(y&1)
			tot = tot * now % mod;
		now = now * now % mod;
		y >>= 1l;
	}
	return tot;
}
void init(){
	for(int i = 1; i <= n; i++) g[i].clear();
	for(int i = 1; i <= n; i++)	ee[i].first = 0, ee[i].second = 1;
	memset(siz, 0 ,sizeof(siz));
}
void dfs1(int u, int fa)
{
	int v;
	siz[u] = 1;
	for(int i = 0; i < g[u].size(); i++){
		v = g[u][i];
		if(v == fa)
			continue;
		dfs1(v, u);
		siz[u] += siz[v];
	}
	if(siz[u] == 1){
		ee[u].first = 1;
		return;
	}
}
void work(){
	int i, u, v;
	bool flag = 1;
	cin >> n;
	for(i = 1; i <= n-1; i++){
		cin >> u >> v;
		if(u != i || v != i+1)
			flag = 0;
		g[u].push_back(v), g[v].push_back(u);
	}
	if(flag){
		cout << 0 << endl;
		return;
	}
	dfs1(1, 0);
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	while(t--){
		init();
		work();
	}
	return 0;
}
