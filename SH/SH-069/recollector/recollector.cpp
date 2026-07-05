#include <bits/stdc++.h>
#define mod 998244353
#define N 5010
#define il inline
using namespace std;
typedef long long ll;
il ll read() {
	ll x = 0, f = 1;
	char ch = getchar();
	while (ch != '-' && !isdigit(ch)) ch = getchar();
	if (ch == '-') f = -1;
	else x = ch - '0';
	ch = getchar();
	while (isdigit(ch)) x = x * 10 + ch - '0', ch = getchar();
	return x * f;
}
// Win@2026SX_Day1#AK!
ll n, nE, hd[N];
ll siz[N], ans[N];
struct node {
	ll p, l;
};
vector <node> oT[N];
il ll qpow(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1) (res *= a) %= mod;
		(a *= a) %= mod; b /= 2;
	}
	return res;
}
il ll inv(ll x) {
	return qpow(x, mod - 2);
}
struct edge {
	ll to, nxt;
} e[N + N];
il void add(ll u, ll v) {
	e[++nE] = (edge){v, hd[u]};
	hd[u] = nE;
}
il void dfs1(ll u, ll fa) {
	siz[u] = 1;
	bool ok = false;
	for (int i = hd[u]; i; i = e[i].nxt) {
		ll v = e[i].to;
		if (v == fa) continue;
		dfs1(v, u); ok = true;
		siz[u] += siz[v];
	}
	if (!ok) oT[u].push_back((node){1, 1});
}
namespace SOLVEBF {
	ll L[N], Ans, op[N], nw[N], nP, curP, curL, curT;
	il void find(ll x) {
		if (x > nP) {
			Ans += curP * curT % mod * inv(curL) % mod;
			Ans %= mod;
			for (int i = 1; i <= nP; ++i)
				L[nw[i] + 1] += curP * nw[i] % mod * inv(curL) % mod;
			return;
		}
		for (int i = 0; i < oT[op[x]].size(); ++i) {
			curL += oT[x][i].l;
			curT += oT[x][i].l * siz[op[x]];
			(curP *= oT[x][i].p) %= mod;
			nw[x] = oT[x][i].l; find(x + 1);
			curL -= oT[x][i].l;
			curT -= oT[x][i].l * siz[op[x]];
			(curP *= inv(oT[x][i].p)) %= mod;
		}
	}
	void dfs(ll u, ll fa) {
		nP = 0;
		for (int i = hd[u]; i; i = e[i].nxt) {
			if (e[i].to == fa) continue;
			op[++nP] = e[i].to;
		}
		for (int i = 1; i <= n; ++i) L[i] = 0;
		Ans = 0; find(1);
		for (int i = 1; i <= n; ++i)
			if (L[i] > 0) oT[u].push_back((node){L[i], i});
		ans[u] = nP - Ans;
	}
}
void solveBF() {
	using namespace SOLVEBF;
	dfs(1, 0);
	ll Res = 0;
	for (int i = 1; i <= n; ++i)
		Res += ans[i];
	cout << Res << "\n";
}
int main() {
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);
	
	ll _; _ = read(); _ = read();
	while (_--) {
		n = read();
		bool ok = true;
		for (int i = 1; i <= n - 1; ++i) {
			ll u, v;
			u = read(); v = read();
			add(u, v); add(v, u);
			if (u != i || v != i + 1) ok = false;
		}
		for (int i = 1; i <= n; ++i)
			oT[i].clear();
		dfs1(1, 0);
		if (ok) cout << "0\n";
		else if (n <= 20) solveBF();
	}
	
	return 0;
}
