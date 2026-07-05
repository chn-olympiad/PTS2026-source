#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 100005, M = 4005;
int tid, n, q, rt, dg[N], de[N], fa[N], fz[M], f[M][M];
vector<int> to[N];
inline int f1(int x, int y){
	if (y == x) return 1;
	if (x == rt) return 2;
	if (y == rt) return 2;
	return 3;
}
void dfs(int u){
	for (int v : to[u]) if (v != fa[u])
	fa[v] = u, de[v] = de[u] + 1, dfs(v);
}
void dfss(int u){
	for (int v : to[u]) if (v != fz[u]) fz[v] = u, dfss(v);
}
int dis(int u, int v){int ans = 1;
	while (u != v){
		if (de[u] < de[v]) swap(u, v);
		u = fa[u], ans ++;
	}return ans;
}
inline int gid(int x, int y){
	if (x == fa[y]) return y << 1;
	return x << 1 | 1;
}
int comp(int z1, int u1, int z2, int u2){
	int x = gid(z1, u1), y = gid(z2, u2);
	if (f[x][y] != -1) return f[x][y];
	vector<int> vs1, vs2;
	for (int v : to[u1]) if (v != z1) vs1.push_back(v);
	for (int v : to[u2]) if (v != z2) vs2.push_back(v);
	sort(vs1.begin(), vs1.end(), [&](int x, int y){return comp(u1, x, u1, y) == 2;});
	sort(vs2.begin(), vs2.end(), [&](int x, int y){return comp(u2, x, u2, y) == 2;});
	for (int i = 0;;i ++){
		int p = i == vs1.size(), q = i == vs2.size();
		if (p && q) return f[x][y] = 1;
		if (p) return f[x][y] = 0;
		if (q) return f[x][y] = 2;
		int o = comp(u1, vs1[i], u2, vs2[i]);if (o != 1) return f[x][y] = o;
	}
}
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> tid;
	if (tid == 1){
		cin >> n;
		for (int u, v, i = n - 1;i --;)
		cin >> u >> v, dg[u] ++, dg[v] ++;
		rt = 1;
		for (int i = 1;i <= n;i ++) if (dg[i] > 1) rt = i;
		cin >> q;
		for (int s, t, ox, oy, r, ans;q --;){
			cin >> s >> t >> ox >> oy >> r, ans = 0;
			vector<int> lk, lx, ly;
			if (s == t) lk.push_back(s);
			else {
				lk.push_back(rt);
				if (s != rt) lk.push_back(s);
				if (t != rt) lk.push_back(t);
			}
			if (ox == 1) lx = lk;else lx.push_back(s);
			if (oy == 1) ly = lk;else ly.push_back(t);
			for (int x : lx) for (int y : ly) ans += f1(x, y) <= r;
			cout << ans << '\n';
		}
	}
	if (tid == 2){
		cin >> n;
		for (int u, v, i = n - 1;i --;)
		cin >> u >> v, to[u].push_back(v), to[v].push_back(u);
		dfs(1), cin >> q;
		for (int s, t, ox, oy, r, ans;q --;){
			cin >> s >> t >> ox >> oy >> r, ans = 0;
			if (ox == 0 && oy == 0){cout << (s == t) << '\n';continue;}
			if (ox == 1 && oy == 1){cout << dis(s, t) << '\n';continue;}
			cout << "1\n";
		}
	}
	if (5 <= tid && tid <= 8){
		cin >> n, memset(f, -1, sizeof(f));
		for (int u, v, i = n - 1;i --;)
		cin >> u >> v, to[u].push_back(v), to[v].push_back(u);
		dfs(1), cin >> q;
		for (int s, t, ox, oy, r, ans;q --;){
			cin >> s >> t >> ox >> oy >> r, ans = 2;
			memset(fz, 0, n + 1 << 2), dfss(s);
			if (s == t){cout << "1\n";continue;}
			for (int i = 1;i <= n;i ++) if (i != s) ans += comp(fz[t], t, fz[i], i) == 0;
			cout << (ans <= r) << '\n';
		}
	}
}
