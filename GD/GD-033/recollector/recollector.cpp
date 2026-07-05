#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define F(i, l, r) for(int i = (l); i <= (r); ++i)
#define dF(i, r, l) for(int i = (r); i >= (l); --i)
#define vi vector<int>
#define pii pair<int, int>
#define fi first 
#define se second
#define pb push_back
#define Try cerr << 1.*clock()/CLOCKS_PER_SEC << "s\n"
template<typename T> void debug(string s, T x) {
	cerr<<"[" <<s<<"] = [" << x << "]\n";
}
template<typename T, typename... Args> void debug(string s, T x, Args... args) {
	int t = 0;
	F(i, 0, (int)s.size() - 1) if(s[i] == '(') t++;
	else if(s[i] == ')') t--;
	else if(s[i] == ',' && !t) {
		cerr<<"["<<s.substr(0, i) << "] = [" << x << "] | ";
		debug(s.substr(s.find_first_not_of(' ', i + 1)), args...);
		break;
	}
}

#ifdef orzz
#define Debug(...) debug(#__VA_ARGS__, __VA_ARGS__)
#else
#define Debug(...)
#endif

int ri() {
	int x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9') {
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9') {
		x = x * 10 + c - 48;
		c = getchar();
	} return x * f;
}
#define Mry fprintf(stderr, "%lf\n", 1.*(&Mbe-&Med)/1024./1024.)
bool Mbe;
const int mod = 998244353;
const int _ = 2e5 + 5;

int n, f[5005][5005], sz[_], Ans, mxd[_], inv[_], hson[_];

int g[5005][5005];

vi d[_];

void add(int &x, int y) {
	x += y;
	if(x >= mod) x -= mod;
}

int qpow(int x, int y) {
	int res = 1;
	while(y) {
		if(y&1) res=1ll*res*x%mod;
		x=1ll*x*x%mod, y>>=1;
	} return res;
}

typedef long long ll;

struct Barrett {
	ll p;
	void init() {
		p = (__int128(1)<<64)/mod;
	}
	ll operator() (ll x) {
		ll w = x-((__int128(p)*x)>>64)*mod;
		return w >=mod?w-mod:w;
	}
} Mod;

int Sm;

void dfs(int u, int fa) {
	sz[u] = 1;
	mxd[u] = 1;
	if(fa) d[u].erase(find(d[u].begin(), d[u].end(), fa));
	int len = d[u].size();
	F(k, 0, n) f[u][k] = 0;
	if(!len) {
		f[u][1] = 1;
		return;
	}
	hson[u] = 0;
	for(int v : d[u]) {
		dfs(v, u);
	}
	sort(d[u].begin(), d[u].end(), [&](int x, int y) { return mxd[x] < mxd[y]; });
	for(int v : d[u]) {
		if(mxd[u]<=mxd[v]+1) {
			mxd[u] = mxd[v]+1;
			hson[u] = v;
		}
	}
	F(k, 0, n) g[0][k] = 0;
	g[0][0]=1;
	static int vl[_];
	vl[0] = 0;
	F(j, 0, len - 1) {
		int v = d[u][j];
		F(k, 0, n) g[j+1][k] = 0;
		F(p, 0, sz[u]) F(q, 0, sz[v]) {
			add(g[j+1][p+q], 1ll*g[j][p]*f[v][q]%mod);
		}
		sz[u] += sz[v];
		vl[j+1] = vl[j]+mxd[v];
	}
	sz[u] = 1;
	auto *cur = f[0], *cur2 = f[n+1];
	F(k, 0, n) cur2[k] = 0;
	cur2[0] = 1;
	sz[u] = 1;
	int sm = 0;
	F(j, 0, len - 2) sm += mxd[d[u][j]];
	int lst = 0;
	dF(j, len - 1, 0) {
		int v = d[u][j];
		F(k, 0, n) cur[k] = 0;
		// F(z, 0, min(n, lst+vl[j])) {
		// 	int lim = max(0, z-vl[j]);
		// 	unsigned long long w = 0;
		// 	F(p, lim, lst) {
		// 		w += 1ull*cur2[p]*g[j][z-p];
		// 		if(p%30==0) w%=mod;
		// 	}
		// 	cur[z] = w%mod;
		// 	// F(p, lim, lst) {
		// 	// 	add(cur[z], 1ll*cur2[p]*g[j][z-p]%mod);
		// 	// }
		// }
		F(p, 0, lst) if(cur2[p]) F(q, 0, min(n-p, vl[j])) add(cur[p+q], 1ll*cur2[p]*g[j][q]%mod);
		F(p, 0, mxd[v]) {
			int mx2 = v!=hson[u]?n-p:min(n-p, sm);
			int res = 0, res2 = 0;
			F(q, 0, mx2) {
				add(res, 1ll*inv[p+q]*cur[q]%mod);
				add(res2, cur[q]);
				// add(f[u][p+1], 1ll*cur[q]*f[v][p]%mod*p%mod*inv[p+q]%mod);
				// add(Ans, 1ll*cur[q]*f[v][p]%mod*(1+mod-1ll*p*inv[p+q]%mod)%mod*sz[v]%mod);
			}
			add(f[u][p+1], 1ll*f[v][p]*p%mod*res%mod);
			add(Ans, 1ll*f[v][p]*sz[v]%mod*res2%mod);
			add(Ans, mod-1ll*sz[v]*f[v][p]%mod*p%mod*res%mod);
		}
		F(k, 0, n) cur[k] = 0;
		F(p, 0, sz[u]) F(q, 0, sz[v]) {
			add(cur[p+q], 1ll*cur2[p]*f[v][q]%mod);
		}
		sz[u] += sz[v];
		F(k, 0, n) cur2[k] = cur[k];
		lst += mxd[v];
	}
}

void solve() {
	n = ri();
	F(i, 1, n) d[i].clear();
	F(i, 1, n - 1) {
		int u = ri(), v = ri();
		d[u].pb(v), d[v].pb(u);
	}
	Ans = 0;
	dfs(1, 0);
	Debug(Sm);
	cout << Ans << '\n';
}

bool Med;
signed main() {
	Mry;
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	Mod.init();
	inv[0] = inv[1] = 1;
	F(i, 2, 5001) inv[i] = 1ll*(mod-mod/i)*inv[mod%i]%mod;
	ri();
	int T = ri();
	while(T--) solve();
	Try;
	return 0;
}