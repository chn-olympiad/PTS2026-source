#include <bits/stdc++.h>
using namespace std;
using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;
#define FOR(i, n, m) for(int i = (n); i <= (m); i ++ )
#define ROF(i, n, m) for(int i = (n); i >= (m); i -- )
#define REP(i, n) for(int i = 0; i < (n); i ++)
using PII = pair<int, int>;
template < typename T >
using VC = vector<T>;
using VI = VC<int>;
template < typename T >
using pq_max = priority_queue<T>;
template < typename T >
using pq_min = priority_queue<T, VC<T>, greater<T>>;
#define pb push_back
#define eb emplace_back
#define FI(v) v.first
#define SE(v) v.second
#define SZ(v) int(size(v))
template < typename A , typename B >
inline bool chmax(A & x, B y) { return x < y ? (x = y, true) : false; }
template < typename A , typename B >
inline bool chmin(A & x, B y) { return x > y ? (x = y, true) : false; }
#define endl '\n'
template < typename T >
void rd_s(T & x) { cin >> x; }
void read() {}
template < typename H , typename ... T>
void read(H & h, T & ... t) { rd_s(h); read(t ...); }
template < typename T >
void pt_s(T x) { cout << x; }
void print() { pt_s(endl); }
template < typename H , typename ... T>
void print(H h, T ... t) { pt_s(h); if(sizeof ... (t)) pt_s(' '); print(t ...); }
#define INT(...) int __VA_ARGS__; read(__VA_ARGS__)
#define UINT(...) uint __VA_ARGS__; read(__VA_ARGS__)
#define LL(...) ll __VA_ARGS__; read(__VA_ARGS__)
#define ULL(...) ull __VA_ARGS__; read(__VA_ARGS__)
#define CHAR(...) char __VA_ARGS__; read(__VA_ARGS__)
#define STR(...) string __VA_ARGS__; read(__VA_ARGS__)
bool __ST__;
const int N = 5e3 + 5;
const int P = 998244353;
inline int add(int x, int y) { return x + y < P ? x + y : x + y - P; }
inline void Add(int & x, int y) { x = x + y < P ? x + y : x + y - P; }
inline int sub(int x, int y) { return x < y ? x - y + P : x - y; }
inline void Sub(int & x, int y) { x = x < y ? x - y + P : x - y; }
inline int mul(int x, int y) { return (1ll * x * y) % P; }
inline void Mul(int & x, int y) { x = (1ll * x * y) % P; }
int fp(int x, int y) {
	int res = 1;
	for(; y; y >>= 1) {
		if(y & 1) Mul(res, x);
		Mul(x, x);
	}
	return res;
}
int n, inv[N];
VI e[N];
int f[N][N], dep[N];
int F[N], G[N];
int A[N][N];
int dp[N][N];
int ans;
bool __ED__;
void init(int n) {
	FOR(i, 1, n) inv[i] = fp(i, P - 2); 
}
void dfs1(int u, int fa) {
	bool leaf = 1; dep[u] = 1;
	for(int v : e[u]) {
		if(v == fa) continue;
		dfs1(v, u); leaf = 0;
		chmax(dep[u], dep[v] + 1);
	}
	FOR(i, 0, dep[u]) f[u][i] = 0;
	if(leaf) { f[u][1] = 1; return; }
	FOR(i, 0, n) F[i] = G[i] = 0;
	int sz = 0; F[0] = 1;
	for(int v : e[u]) {
		if(v == fa) continue;
		sz += dep[v];
		FOR(k, 0, sz) G[k] = 0;
		ROF(k, sz, 0) ROF(i, min(k, dep[v]), 1)
			Add(G[k], mul(F[k - i], f[v][i]));
		FOR(k, 0, sz) F[k] = G[k];
	}
	for(int v : e[u]) {
		if(v == fa) continue;
		FOR(k, 0, sz) G[k] = F[k];
		int pos = 0;
		FOR(i, 1, dep[v]) if(f[v][i]) { pos = i; break; }
		int lim = sz - pos;
		FOR(k, 0, lim) G[k] = G[k + pos];
		int iv = fp(f[v][pos], P - 2);
		FOR(k, 0, lim) Mul(G[k], iv);
		FOR(k, 0, lim) if(G[k]) FOR(i, 1, dep[v] - pos) if(i + k <= lim)
			Sub(G[k + i], mul(G[k], mul(f[v][i + pos], iv)));
		FOR(i, 0, n) A[v][i] = 0;
		FOR(i, 0, lim) A[v][i] = G[i];
		FOR(k, 0, lim) if(G[k]) FOR(i, 1, dep[v]) {
			int res = f[v][i];
			Mul(res, G[k]);
			Mul(res, i);
			Mul(res, inv[k + i]);
			Add(f[u][i + 1], res);
		}
	}
}
void dfs2(int u, int fa) {
	int sum = 0;
	FOR(i, 1, dep[u]) Add(sum, mul(dp[u][i], f[u][i]));
	Add(ans, sum); Add(sum, 1);
	for(int v : e[u]) {
		if(v == fa) continue;
		FOR(i, 0, dep[v]) dp[v][i] = 0;
		FOR(i, 1, dep[v]) Add(dp[v][i], sum);
		FOR(k, 0, n) if(A[v][k]) FOR(i, 1, dep[v]) {
			int res = 1;
			Mul(res, A[v][k]);
			Mul(res, i);
			Mul(res, inv[k + i]);
			Sub(dp[v][i], res);
		}
	}
	for(int v : e[u]) {
		if(v == fa) continue;
		dfs2(v, u);
	}
}
void solve() {
	read(n); init(n);
	FOR(i, 1, n) e[i].clear();
	REP(_, n - 1) {
		INT(u, v);
		e[u].pb(v);
		e[v].pb(u);
	}
	dfs1(1, 0);
	ans = 0;
	FOR(i, 1, dep[1]) dp[1][i] = 0;
	dfs2(1, 0);
	print(ans);
}
int main() {
	// print(abs(& __ST__ - & __ED__) / 1e6, "MB");
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	INT(I, T); while(T --)
	solve();
	return 0;
}