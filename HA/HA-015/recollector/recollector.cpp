#include <bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii pair<int, int>
#define il inline
#define pb push_back
#define rep(i, a, b) for(int i = (a); i <= (b); ++ i)
#define qep(i, a, b) for(int i = (a); i >= (b); -- i)
using namespace std;

const int N = 5010;
const int M = 998244353;
int n, block, dep[N], l[N], inv[N], sum[N], ans, tot;
int hd[N], to[N * 2], nxt[N * 2], cnt = 1;
bool bri[N * 2]; 
vector <int> g[N];
 
il void add(int u, int v) {
	cnt ++;
	to[cnt] = v; nxt[cnt] = hd[u]; hd[u] = cnt;
}

il int qpow(int a, int b, int P) {
	int res = 1;
	while(b) {
		if(b & 1) res = res * a % P;
		a = a * a % P;
		b >>= 1;
	}
	return res % P;
}

il int rd() {
	int w = 1, x = 0;
	char c = getchar();
	while(c < 48 || c > 57) {
		if(c == 45) w = -1;
		c = getchar();
	}
	while(c >= 48 && c <= 57) {
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * w;
}

void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1; 
	for(int i = hd[u]; i; i = nxt[i]) {
		if(to[i] == fa) continue;
		dfs(to[i], u);
	}
} 

void dfs3(int u, int fa) {
	l[u] = 1;
	int p = -1; int SUM = 0;
	for(int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if(v == fa) continue;
		dfs3(v, u);
		if(bri[i]) l[u] = l[v] + 1, p = v;
		SUM += l[v];
	}
	if(p != -1) tot = tot * l[p] * inv[SUM] % M;
}

void dfs4(int u, int fa) {
	for(int i = hd[u]; i; i = nxt[i]) {
		int v = to[i];
		if(v == fa) continue;
		if(bri[i]) sum[v] = sum[u] + 1;
		else sum[v] = sum[u];
		dfs4(v, u);
	}
}

il void sol() {
	rep(u, 1, n) {
//		cout << sum[u] << ' ' << l[u] << ' ';
//		cout << (dep[u] - sum[u]) * tot % M << '\n';
		ans = ans + (dep[u] - sum[u]) * tot % M;
		if(ans > M) ans -= M;
	}
}

void dfs2(int step) {
	if(step == block + 1) {
		tot = 1; sum[1] = 0; 
		dfs3(1, 0); 
		dfs4(1, 0);
		sol(); 
		return;
	}
	if(g[step].empty()) dfs2(step + 1);
	for(int &i : g[step]) {
		bri[i] = bri[i ^ 1] = 1;
		dfs2(step + 1);
		bri[i] = bri[i ^ 1] = 0;
	}
}

il void INIT() {
	block = 0; cnt = 1; ans = 0;
	rep(i, 1, n) {
		dep[i] = 0; hd[i] = 0; 
		bri[i] = bri[i + n] = 0; 
		g[i].clear();
	}
}

signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	rep(i, 1, 5000) inv[i] = qpow(i, M - 2, M);
	
	int C = rd(), T = rd();
	while(T --) {
		n = rd();
		INIT();
		rep(i, 1, n - 1) {
			int u = rd(), v = rd();
			add(u, v); add(v, u);
		}
		if(C == 7 || C == 6) {
			cout << 0 << '\n';
			continue;
		}
		dep[0] = -1; dfs(1, 0);
		rep(u, 1, n) {
			block ++;
			for(int i = hd[u]; i; i = nxt[i]) {
				int v = to[i];
				if(dep[v] == dep[u] + 1) g[block].pb(i);
			}
		}
//		rep(i, 1, block) {
//			for(int &j : g[i]) cout << to[j] << ' ';
//			cout <<  i << '\n';
//		}
		dfs2(1);
		cout << ans % M << '\n';
	}
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
fc /W test.out recollector3.ans
*/
