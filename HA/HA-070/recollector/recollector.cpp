#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e3 + 5, mod = 998244353;
int c, T, n, dep[N], fa[N], maxn;
vector <int> vt[N], dept[N];
int p[N], w[N];
struct node{
	int x, y, z;
}ans[N];
int Pow(int a, int b){
	if (!b)return 1;
	if (b & 1)return Pow(a, b - 1) * a % mod;
	else {
		int s = Pow(a, b >> 1);
		return s * s % mod;
	}
}
void init(){
	for (int i = 1; i <= n; ++i){
		dep[i] = w[i] = ans[i].x = ans[i].y = ans[i].z = p[i] = fa[i] = 0;
		vt[i].clear();
		dept[i].clear();
	}
}
void add(int u, int v){
	vt[u].push_back(v);
}
void dfs1(int u, int fa){
	dep[u] = dep[fa] + 1, maxn = max(maxn, dep[u]);
	::fa[u] = fa;
	w[u] = 0;
	dept[dep[u]].push_back(u);
	int len = vt[u].size(), res = 0;
	if (len == 1 && u != 1){
		w[u] = 1;
		return;
	}
	for (int i = 0; i < len; ++i){
		int v = vt[u][i];
		if (v == fa)continue;
		dfs1(v, u);
		res += w[v];
		(res %= mod);
	}
	for (int i = 0; i < len; ++i){
		int v = vt[u][i];
		if (v == fa)continue;
		p[v] = Pow(res, mod - 2) * w[v] % mod;
	}
	for (int i = 0; i < len; ++i){
		int v = vt[u][i];
		if (v == fa)continue;
		w[u] += Pow(p[v], mod - 2) * (w[v] + 1) % mod;
		w[u] %= mod;
	}
	w[u] = Pow((len - 1) * (len - 1), mod - 2) * w[u] % mod;
	return;
}
void calc(int u, int fa){
	ans[u].x = ans[fa].x * p[u] % mod;
	ans[u].y = (ans[fa].y == 0 ? 1 : ans[fa].y) * p[u] % mod;
	ans[u].x %= mod;
	ans[u].y %= mod;
	for (auto v : dept[dep[fa]]){
		if (v == fa || ::fa[fa] != ::fa[v])continue;
		ans[u].y += ans[v].y * p[u] % mod;
		ans[u].y %= mod;
	}
	ans[u].z = ans[u].x;
	for (auto v : dept[dep[u]]){
		if (u == v || ::fa[u] != ::fa[v])continue;
		ans[u].x += ans[fa].y * p[v] % mod;
		ans[u].x %= mod;
	}
	for (auto v : dept[dep[u]]){
		if (u == v || ::fa[u] != ::fa[v])continue;
		for (auto vv : dept[dep[fa]]){
			if (vv == fa || ::fa[fa] != ::fa[vv])continue;
			ans[u].x += 2 * ans[vv].y * p[v] % mod;
			ans[u].x %= mod;
		}
	}
}
void dfs3(int u, int fa){
	int len = vt[u].size();
	for (int i = 0; i < len; ++i){
		int v = vt[u][i];
		if (v == fa)continue;
		calc(v, u);
	}
	for (int i = 0; i < len; ++i){
		int v = vt[u][i];
		if (v == fa)continue;
		dfs3(v, u);
	}
}
void solve(){
	int s = 1;
	cin >> n;
	init();
	for (int i = 1, u, v; i < n; ++i){
		cin >> u >> v;
		add(u, v);
		add(v, u);
	}
	dfs1(s, 0);
	ans[1].y = 1;
	dfs3(s, 0);
	int m = 0;
	for (int i = 1; i <= n; ++i){
		m += ans[i].x;
		m %= mod;
	}
	cout << m << "\n";
	return;
}
signed main(){
	cin.tie(0)->sync_with_stdio(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> T;
	while (T--){
		solve();
	}
	return 0;
}
/*锟斤烤
是这个烤吗/yiw 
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

19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
*/

/*
recoll/yi
?! recall ?!/yi
/yi
hyw
/bangbangt
memory!

update:
13:25
砂糖是
//freopen
feropen
recoll...ector? 
afo.

表达能力堪比一个成年香蕉
堂堂堂 
*/
