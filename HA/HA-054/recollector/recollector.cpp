#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod = 998244353;
const int N = 5010;

vector<int> g[N];
int dep[N], f[N], out[N];
ll n, aoao, tot;
bool flag = false;

struct node{
	int a, b;
}p[N];

ll ans;

ll qpow(ll a, ll b){
	ll res = 1;
	while(b){
		if(b & 1)res = (res * a) % mod;
		a = (a  * a) % mod;
		b >>= 1;
	}
	return res;
}

void dfs(int u, int fa){
	
	ll sum = 0;
	f[u] = fa;
	for(auto v : g[u]){
		if(v == fa)continue;
		dfs(v, u);
		dep[u] = max(dep[u],dep[v] + 1);
		sum += dep[v];
	}
	if(sum == 0){
		dep[u] = 1;
		return;
	}
	for(auto v : g[u]){
		if(v == fa)continue;
		p[v].a = dep[v];
		p[v].b = sum;
	}
}

void down(int u){
	int cnt = 0;
	for(auto v : g[u]){
		if(v == f[u])continue;
		cnt++;
		down(v);
		dep[u] = max(dep[u], dep[v] + 1);
	}
	if(cnt == 0)dep[u] = 1;
	return;
}

void find(int u, int cnt, int son, pair<int,int> sum){
	if(u == 0){
		if(cnt > 0){
			ans = (ans + sum.first * cnt * qpow(sum.second, mod - 2) % mod) % mod;
		}
		return;
	}
	int num = 0;
	for(auto v : g[u]){
		if(v == f[u])continue;
		if(v!=son)down(v);
		num += dep[v];
	}
	
	for(auto v : g[u]){
		if(v == f[u])continue;
		
		dep[u] = dep[v] + 1;
		cout << aoao << " " << v << " v:" << num << ' ' << dep[v] << '\n';
		find(f[u], (cnt + (v != son)), u, {(sum.first * dep[v]), (sum.second * num)});
	}
	return;
}

void dfs2(int u, int fa){
	//cout << u <<" " << f[u]<< '\n';
	for(auto v : g[u]){
		if(v == fa)continue;
		aoao = v;
		find(u, 0, v, {1,1});
		
		tot = (tot + ans) % mod;
		ans = 0;
		dfs2(v, u);
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c, T;
	cin >> c >> T;
	while(T--){
		cin >> n;
		for(int i = 0; i <= n; i++){
			g[i].clear();
			dep[i] = f[i] = 0;
			p[i].a = p[i].b = 0;
			out[i] = 0;
		}
		tot = 0;
		bool line = 0;
		for(int i = 1; i < n; i++){
			int u, v;
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
			out[u]++;
			if(out[u] > 1)line = 1;
		}
		
		if(!line){
			cout << 0 << '\n';
			continue;
		}
	
		dfs(1, 0);
		dfs2(1, 0);

		cout << tot << '\n';
	}
	
	return 0;
}

/*
5
1 2
1 3
2 4
2 5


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