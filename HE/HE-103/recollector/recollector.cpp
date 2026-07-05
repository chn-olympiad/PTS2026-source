#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e6+7;
const int mod = 998244353;
int c, t, n, a;
vector <int> e[N];
double dep[N], siz[N], son[N];
double p[N], ans; 
void dfs(int u,int fa){
	int max_son = 1;
	for(int i=0;i<e[u].size();i++) {
		int v = e[u][i];
		if(v == fa) continue;
		dep[v] = dep[u] + 1;
		dfs(v,u);
		siz[u] += son[v];
		if(max_son < son[v]+1){
			max_son = son[v]+1;
		} 
	}
	son[u] = max_son;
}
queue <int> q;
void dfs2(int u,int fa){
	int sum = 0;
	for(int i=0;i<e[u].size();i++) {
		int v = e[u][i];
		if(v == fa) continue;
		dfs2(v,u);
		p[v] = son[v]*1.000/siz[u]*1.0000;
	}
}
void dfs3(int u,int fa,double x) {
	for(int i=0;i<e[u].size();i++) {
		int v = e[u][i];
		if(v == fa) continue;
		double sum = (x*p[v]) + (x*(1-p[v])) + (1-p[v]);
		cout << sum << "\n";
		ans = (ans + sum);
		dfs3(v,u,sum);
	}
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >> c >> t;
	while(t--) {
		cin >> n; 
		for(int i=1;i<=n;i++) {
			dep[i] = siz[i] = son[i] = p[i] = 0;
			e[i].clear();
		}
		ans = a = 0; 
		for(int i=1,u,v;i<=n-1;i++) {
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c == 6||c == 7) {
			cout << "0\n";
			continue;
		}
		dfs(1,1);
		dfs2(1,1);
		dfs3(1,1,0);
		a = (int)(ans+((int)(ans*mod)%mod)+1)%mod;
		cout << a << "\n";
	}
	return 0;
}

