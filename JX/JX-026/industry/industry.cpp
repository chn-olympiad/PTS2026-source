#include <iostream>
#include <cstdio>
#include <vector>
#define lowbit(x) (x & (-x))
#define fi first
#define se second
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int inf = 0x3f3f3f3f;
const int N = 1e5 + 7, M = 2005;
bool Begin;
int c, n, m;
int st[N][21], dep[N];
int cnt[N], a[N], f[N];
int B[M][M], rk[M][M];
vector <int> g[N];
void dfs1(int x, int fa){
	dep[x] = dep[fa] + 1, st[x][0] = fa;
	for(auto u : g[x]){
		if(u == fa) continue;
		dfs1(u, x);
	}
}
void get_dep(int x, int fa){
	dep[x] = dep[fa] + 1, f[x] = fa;
	for(auto u : g[x]){
		if(u == fa) continue;
		get_dep(u, x);
	}
}
int lca(int x, int y){
	if(dep[x] < dep[y]) swap(x, y);
	for(int i = 17; i >= 0; i--)
		if(dep[st[x][i]] >= dep[y]) x = st[x][i];
	if(x == y) return x;
	for(int i = 17; i >= 0; i--)
		if(st[x][i] != st[y][i]) x = st[x][i], y = st[y][i];
	return st[x][0];
}
int D(int x, int y){
	int p = lca(x, y);
	return dep[x] + dep[y] - dep[p] * 2;
}
bool End;
int main(){
	//freopen("text.in", "r", stdin);
	//freopen("text.out", "w", stdout);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> c;
	cin >> n;
	for(int i = 1; i < n; i++){
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	} 
	dfs1(1, 0);
	for(int j = 1; (1 << j) <= n; j++)
		for(int i = 1; i <= n; i++)
			st[i][j] = st[st[i][j - 1]][j - 1];
	cin >> m;
	if(c == 2){
		for(int i = 1; i <= m; i++){
			int s, t, opt1, opt2, r;
			cin >> s >> t >> opt1 >> opt2 >> r;
			if(!opt1 && !opt2) cout << (s == t) << "\n";
			else if(opt1 && opt2) cout << D(s, t) + 1 << "\n";
			else cout << "1\n";
		}
		return 0;
	}else if(c == 1){
		int root = 0;
		for(int i = 1; i <= n; i++) if(g[i].size() > g[root].size()) root = i;
		for(int i = 1; i <= m; i++){
			int s, t, opt1, opt2, r;
			cin >> s >> t >> opt1 >> opt2 >> r;
			if(!opt1 && !opt2){
				int rk = 0;
				if(s == t) rk = 1;
				else if(s == root) rk = 2;
				else if(t == root) rk = 2;
				else rk = 3;
				if(rk <= r) cout << "1\n";
				else cout << "0\n";
			}else if(opt1 && opt2){
				int sum1 = 0, sum2 = 0, sum3 = 0;
				if(s == t) sum1 = 1;
				else if(s == root || t == root) sum1 = 2, sum2 = 2;
				else sum1 = 3, sum2 = 4, sum3 = 2;
				int sum = 0;
				if(r >= 1) sum += sum1;
				if(r >= 2) sum += sum2;
				if(r >= 3) sum += sum3;
				cout << sum << "\n";
			}else{
				int sum1 = 0, sum2 = 0, sum3 = 0;
				if(s == t) sum1 = 1;
				else if(s == root || t == root) sum1 = 1, sum2 = 1;
				else sum1 = 1, sum2 = 1, sum3 = 1;
				int sum = 0;
				if(r >= 1) sum += sum1;
				if(r >= 2) sum += sum2;
				if(r >= 3) sum += sum3;
				cout << sum << "\n";
			}
		}
	}else{
		for(int rt = 1; rt <= n; rt++){
			get_dep(rt, 0);
			for(int i = 1; i <= n; i++) cnt[dep[i]]++;
			for(int i = n; i >= 1; i--) cnt[i] += cnt[i + 1];
			for(int i = 1; i <= n; i++) a[cnt[dep[i]]--] = i;
			int lst = n + 1;
			for(int i = n; i >= 1; i--){
				if(dep[a[i]] == dep[a[i - 1]]) continue;
				for(int j = i; j < lst; j++){
					int tot = 0;
					for(auto u : g[a[j]]) if(u != f[a[j]]) B[a[j]][++tot] = rk[rt][u];
					B[a[j]][++tot] = 0;
				}
				for(int j = i; j < lst; j++){
					int k = n - lst + 1;
					for(int p = i; p < lst; p++){
						if(p == j) continue;
						int s = 1;
						while(B[a[j]][s] == B[a[p]][s] && B[a[j]][s]) s++;
						if(B[a[j]][s] >= B[a[p]][s]) k++;
					}
					rk[rt][a[j]] = k;
				}
				lst = i;
			}
		}
		for(int i = 1; i <= m; i++){
			int s, t, opt1, opt2, r;
			cin >> s >> t >> opt1 >> opt2 >> r;
			int p = n - rk[s][t];
			//cout << p << " ";
			if(r >= p) cout << "1\n";
			else cout << "0\n";
		}
	}
	//cerr << abs(&Begin - &End) / 1024 / 1024 * 4 << " ";
	return 0;
}
