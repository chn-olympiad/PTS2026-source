#include <bits/stdc++.h>
#define _rep(i,a,b) for(int i = a; i <= b; ++i)
// #define debug(...) 0
//#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
using ll = long long; using pii = pair<int,int>;
int in(void) { int x; scanf("%d", &x); return x; }
ll inl(void) { ll x; scanf("%lld", &x); return x; }
// auto TST = chrono::system_clock::now();
const int kN = 5050, p = 998244353;
vector<int> g[kN]; int n;
int dep[kN], mxdep[kN], son[kN], fa[kN], siz[kN], iv[kN];
void dfs1(int u, int f) {
	fa[u] = f, dep[u] = mxdep[u] = dep[f] + 1, son[u] = 0, siz[u] = 1;
	for(auto &v : g[u]) if(v != f) {
		dfs1(v, u), mxdep[u] = max(mxdep[u], mxdep[v]), siz[u] += siz[v];
		if(mxdep[v] > mxdep[son[u]]) son[u] = v;
	} 
	// debug("u = %d, son = %d\n", u, son[u]);
}
int inv(int x) { return x == 1 ? 1 : 1ll * inv(p % x) * (p - p / x) % p; }
int f[kN][kN], cz[kN]; ll ans;
void dfs2(int u) {
	for(auto &v : g[u]) if(v != fa[u]) dfs2(v);
	if(!son[u]) {
		f[u][1] = 1, cz[u] = 1;
		return;
	}
	static int tmp[kN], _t[kN]; 
	int tp = 1;
	for(auto v : {son[u]}) if(v != fa[u]) {
		tmp[0] = 1;
		for(auto &w : g[u]) if(v != w && w != fa[u]) {
			_rep(a,0,tp - 1 + mxdep[w] - dep[w] + 1) _t[a] = 0;
			_rep(a,0,tp - 1) if(tmp[a]) _rep(b,cz[w],mxdep[w] - dep[w] + 1)
				_t[a + b] = (_t[a + b] + 1ll * tmp[a] * f[w][b]) % p;
			tp += mxdep[w] - dep[w] + 1;
			_rep(a,0,tp - 1) tmp[a] = _t[a];
		} 
		_rep(b,cz[v],mxdep[v] - dep[v] + 1) {
			_rep(c,0,tp - 1) if(tmp[c]) {
				int P = 1ll * b * iv[b + c] % p * f[v][b] % p * tmp[c] % p;
				ans -= 1ll * siz[v] * P % p;
				f[u][b + 1] += P;  
				if(f[u][b + 1] >= p) f[u][b + 1] -= p;
			}
		}
	}
	{
		int w = son[u];
		_rep(a,0,tp - 1 + mxdep[w] - dep[w] + 1) _t[a] = 0;
		_rep(a,0,tp - 1) if(tmp[a]) _rep(b,cz[w],mxdep[w] - dep[w] + 1)
			_t[a + b] = (_t[a + b] + 1ll * tmp[a] * f[w][b]) % p;
		tp += mxdep[w] - dep[w] + 1;
		_rep(a,0,tp - 1) tmp[a] = _t[a];
	}
	for(auto &v : g[u]) if(v != son[u] && v != fa[u]) {
		int m = mxdep[v] - dep[v] + 1;
		static int val[kN];
		int _iv = inv(f[v][cz[v]]);
		_rep(j,cz[v],tp - 1) {
			ll R = tmp[j];
			_rep(k,cz[v] + 1,min(m,j)) if(val[j - k]) R -= 1ll * f[v][k] * val[j - k] % p;
			R = (R % p + p) % p, R = R * _iv % p, val[j - cz[v]] = R;
			if(R) {
				_rep(b,cz[v],mxdep[v] - dep[v] + 1) {
					int P = 1ll * b * iv[b + j - cz[v]] % p * f[v][b] % p * R % p;
					ans -= 1ll * siz[v] * P % p, f[u][b + 1] = (f[u][b + 1] + P) % p;
				}
			} 
			// _rep(b,0,mxde[v] - dep[v] + 1)
			// debug("v = %d, val[%d] = %d\n", v, j - cz, val[j - cz]); 
		}
	}
	cz[u] = 0; while(!f[u][cz[u]]) ++cz[u];
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	iv[1] = 1; _rep(i,2,5000) iv[i] = 1ll * (p - p / i) * iv[p % i] % p;
	in(); int T = in();
	while(T--) {
		memset(f, 0, sizeof(f));
		n = in();
		_rep(i,2,n) {
			int u = in(), v = in();
			g[u].push_back(v), g[v].push_back(u);
		}
		dfs1(1, 0);
		ans = 0, dfs2(1);
		_rep(i,1,n) ans += dep[i] - 1;
		printf("%lld\n", (ans % p + p) % p);
		_rep(i,1,n) g[i].clear();
	}
	// chrono::duration<double> tot = chrono::system_clock::now() - TST;
	// debug("Time used = %.6lf\n", tot.count());
	return 0;	
}
