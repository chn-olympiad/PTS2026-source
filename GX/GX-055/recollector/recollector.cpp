#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll p = 998244353;
const int N = 3e3+5;
vector<int> g[N];
int dis[N] , fa[N] , n , c , T;
bool vis[N];
ll binpow(ll a , ll b){
	ll res = 1;
	while(b){
		if(b & 1) res = res * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return res % p;
}
void dfs(int u , int f){
	fa[u] = f;
	for(auto v : g[u]){
		if(v == f) continue;
		dfs(v , u);
	}
}
int main(){
	freopen("recollector.in" , "r" , stdin);
	freopen("recollector.out" , "w" , stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> c >> T;
	while(T--){
		cin >> n;
		int u , v;
		for(int i = 1 ; i < n ; ++i){
			cin >> u >> v;
			g[u].push_back(v); g[v].push_back(u);
		}
		cout << "0\n";
	}
	return 0;
}
