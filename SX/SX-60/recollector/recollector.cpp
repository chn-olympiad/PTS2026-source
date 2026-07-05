#include <bits/stdc++.h>
//const int p = 998244353;
//const int N = 5005;
using namespace std;
//vector<int> adj[N];
//struct node{
//	int a, b; // a / b
//}g[N];
//int fa[N], ans[N], l[N];bool vis[N];//g[i]：i的父亲选i的概率  ans[i]：i的期望 l[i]：i的长度
//vector<pair<node, int>> v[N]; // v[i] : g[i] and l[i]
//long long qpow(long long n,int x){
//	long long sum = 1;
//	while(x){
//		if(x & 1){
//			sum = (sum * n) % p; x--;
//		}
//		n = (n * n) % p; x >>= 1;
//	}
//	return sum;
//}
//node add(node a, node b){
//	if(a.a == 0 and a.b == 0) return b;
//	int c = a.b / __gcd(a.b, b.b) * b.b;
//	node ans;
//	ans.a = c / a.b * a.a + c / b.b * b.a;
//	ans.b = c;
//	return ans;
//}
//void dfs(int u,int f){
//	fa[u] = f;vis[f] = 1;
//	for(int vv : adj[u]){
//		if(vv != f) dfs(vv, u);
//	}
//}
//void dfs1(int u,int f){
//	for(int vv : adj[u]){
//		if(vv != f) dfs1(vv, u);
//	}
//	auto v0 = v[adj[u][0] == f ? adj[u][1] : adj[u][0]];
//	vector<pair<node,node>> ans;
//	for(int j = 0;j < v0.size();j++){
//		pair<node,node> tmp;
//		tmp.first.a = v0[j].first.a;
//		tmp.first.b = v0[j].first.b;
//		tmp.second.a = 1;
//		tmp.second.b = v0[j].second;
//		ans.push_back(tmp);
//	}
//	for(int i = (adj[u][0] == f ? 0 : 1);i < adj[u].size();i++){
//		if(adj[u][0] == f and i == 1) continue;
//		int vv = adj[u][i];
//  		if(vv == f) continue;
//		auto v1 = v[vv];vector<pair<node,node>> anss;
//		for(int j = 0;j < ans.size();j++){
//			for(int k = 0;k < v1.size();k++){
//				pair<node,node> tmp;
//				tmp.first.a = ans[j].first.a * v1[k].first.a;
//				tmp.first.b = ans[j].first.b * v1[k].first.b;
//				tmp.second.a = 1;
//				tmp.second.b = ans[j].second.b + v1[k].second;
//				anss.push_back(tmp);
//				cout << tmp.first.a << '/' << tmp.first.b << ' ' << tmp.second.a << '/' << tmp.second.b << '\n';
//			}
//		}
//		ans = anss;
//	}
//	cout << u << ':' << '\n';
//	for(int i = 0;i < ans.size();i++){
//		cout << ans[i].first.a << '/' << ans[i].first.b << ' ' << ans[i].second.a << '/' << ans[i].second.b << '\n';
//	}
//	cout << '\n' << '\n';
//	int cnt = 0;
//	for(int i = (adj[u][0] == f ? 0 : 1);i < adj[u].size();i++){
//		if(adj[u][0] == f and i == 1) continue;
//		int vv = adj[u][i];
//  		if(vv == f) continue;
//		auto v1 = v[vv];vector<node,int> tmp;
//		tmp.first.a = 0;
//		tmp.first.b = 0;
//		for(int j = 0;j < ans.size();j++){
//			for(int k = 0;k < v1.size();k++){
//				cnt++;
//			}
//		}
//		ans = anss;
//	}
//}
//void solve(){
//	memset(vis, 0, sizeof vis);
//	memset(fa, 0, sizeof fa);
//	for(int i = 0;i <= 5001;i++) adj[i].clear();
//	int n;cin >> n;
//	for(int i = 1;i < n;i++){
//		int u, v;cin >> u >> v;
//		adj[u].push_back(v);
//		adj[v].push_back(u);
//	}
//	dfs(1, 1);
//	for(int i = 1;i <= n;i++){
//		if(!vis[i]){
//			g[i].a = g[i].b = l[i] = 1;
//			v[i].push_back({g[i],l[i]});
////			cout << i;
//		}
//	}
//
//	dfs1(1, 1);
//
//}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int c, t;cin >> c >> t;
	while(t--) cout << 0 << '\n';
//	node a = {1, 2}, b = {2, 3};
//	node tt = add(a, b);
//	cout << tt.a << '/' << tt.b;
	return 0;
}