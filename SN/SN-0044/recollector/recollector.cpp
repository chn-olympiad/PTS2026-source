#include <bits/stdc++.h>
#define il inline

using namespace std;
const int N = 5000 + 5;
const int Inf = 2e9, P = 998244353;
il int Add(int x, int y) {return x + y >= P ? x + y - P : x + y;} il void pls(int &x, int y) {x = Add(x, y);}
il int Del(int x, int y) {return x - y < 0  ? x - y + P : x - y;} il void sub(int &x, int y) {x = Del(x, y);}
template <typename T> il void chkmin(T &x, T y) {x = min(x, y);}
template <typename T> il void chkmax(T &x, T y) {x = max(x, y);}
bool Beg;
namespace My_Space {
struct IO {
	static const int Size = (1 << 21);
	char buf[Size], *p1, *p2; int st[105], Top;
	~IO() {clear();}
	il void clear() {fwrite(buf, 1, Top, stdout); Top = 0;}
	il char gc() {return p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Size, stdin), p1 == p2) ? EOF : *p1++;}
	il void pc(char c) {(Top == Size) && (clear(), 0); buf[Top++] = c;}
	il IO &operator >> (char &c) {while(c = gc(), isspace(c)); return *this;}
	template <typename T> il IO &operator >> (T &x) {
		x = 0; bool f = 0; char c = gc();
		while(!isdigit(c)) {if(c == '-') f = 1; c = gc();}
		while(isdigit(c)) x = (x << 1) + (x << 3) + (c ^ 48), c = gc();
		f ? x = -x : 0;
		return *this;
	}
	il IO &operator << (const char c) {pc(c); return *this;}
	template <typename T> il IO &operator << (T x) {
		if(x < 0) pc('-'), x = -x;
		do st[++st[0]] = x % 10, x /= 10; while(x);
		while(st[0]) pc('0' + st[st[0]--]);
		return *this;
	}
	il IO &operator << (const char *s) {for(int i = 0; s[i]; i++) pc(s[i]); return *this;}
}fin, fout;

int C, T;
int n, inv[N];
int head[N], edgenum;
struct node {
	int nxt, to;
}edge[N << 1];
il void add(int u, int v) {
	edge[++edgenum] = {head[u], v}; head[u] = edgenum;
	edge[++edgenum] = {head[v], u}; head[v] = edgenum;
}

int f[N][N], siz[N], len[N], sum[N];
int tot, p[N], g[N][N], top[N], dp[N], tmp[N], now;
int c[N][N];
int ans;

il void solve(int d, int l, int r, int x) {
	if(l == r) {
		for(int i = 0; i <= now; i++) {
			if(!dp[i]) continue;
			for(int j = 0; j <= top[l]; j++) {
				if(!g[l][j]) continue;
				int ret = 1ll * dp[i] * g[l][j] % P * j % P * inv[i + j] % P;
				pls(f[x][j + 1], ret);
				pls(sum[p[l]], ret);
			}
		}
		return ;
	}
	int mid = (l + r) >> 1, cnt = now;
	for(int i = 0; i <= now; i++) c[d][i] = dp[i];
	for(int i = l; i <= mid; i++) {
		for(int j = 0; j <= now; j++) tmp[j] = dp[j], dp[j] = 0;
		for(int j = now; j >= 0; j--) {
			for(int k = 0; k <= top[i]; k++) {
				pls(dp[j + k], 1ll * tmp[j] * g[i][k] % P);
			}
		}
		now += top[i];
	}
	solve(d + 1, mid + 1, r, x);
	for(int i = 0; i <= now; i++) dp[i] = 0;
	now = cnt;
	for(int i = 0; i <= now; i++) dp[i] = c[d][i];
	for(int i = mid + 1; i <= r; i++) {
		for(int j = 0; j <= now; j++) tmp[j] = dp[j], dp[j] = 0;
		for(int j = now; j >= 0; j--) {
			for(int k = 0; k <= top[i]; k++) {
				pls(dp[j + k], 1ll * tmp[j] * g[i][k] % P);
			}
		}
		now += top[i];
	}
	solve(d + 1, l, mid, x);
	for(int i = 0; i <= now; i++) dp[i] = 0;
	now = cnt;
	for(int i = 0; i <= now; i++) dp[i] = c[d][i];
}

il void dfs(int x, int fth) {
	siz[x] = 1; len[x] = 0;
	for(int i = head[x]; i; i = edge[i].nxt) {
		int to = edge[i].to;
		if(to == fth) continue;
		dfs(to, x);
		siz[x] += siz[to];
	}
	if(siz[x] == 1) {f[x][1] = 1; len[x] = 1; return ;}
	tot = 0;
	for(int i = head[x]; i; i = edge[i].nxt) {
		int to = edge[i].to;
		if(to == fth) continue;
		len[x] = max(len[x], len[to] + 1);
		p[++tot] = to;
		for(int j = 0; j <= len[to]; j++) g[tot][j] = f[to][j];
		top[tot] = len[to];
	}
	now = 0; dp[0] = 1;
	solve(1, 1, tot, x);
	for(int i = 1; i <= tot; i++) pls(ans, 1ll * Del(1, sum[p[i]]) * siz[p[i]] % P);
}

il void solve() {
	fin >> n; inv[1] = 1;
	for(int i = 2; i <= n; i++) inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
	edgenum = ans = 0;
	for(int i = 0; i <= n; i++) {
		head[i] = sum[i] = dp[i] = 0;
		for(int j = 0; j <= n; j++) f[i][j] = 0;
	}
	int tp = 0;
	for(int i = 1; i < n; i++) {
		int u, v; fin >> u >> v;
		if(u == 1 || v == 1) tp++;
		add(u, v);
	}
	if(tp == n - 1) {
		fout << n - 2 << '\n';
		return ;
	}
	dfs(1, 0);
	fout << ans << '\n';
}

il void main() {
	fin >> C >> T;
	while(T--) solve();
}
}
il void File() {freopen("recollector.in", "r", stdin); freopen("recollector.out", "w", stdout);}
bool End;
il void Usd() {cerr << (&Beg - &End) / 1024.0 / 1024.0 << "MB " << (double)clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";}
int main() {
	File();
	My_Space::main();
	Usd();
	return 0;
}

