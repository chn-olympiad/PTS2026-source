// last dance.
#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define F(i, l, r) for(int i = (l); i <= (r); ++i)
#define dF(i, r, l) for(int i = (r); i >= (l); --i)
#define pb push_back
#define fi first 
#define se second
#define vi vector<int>
#define pii pair<int, int>
#define Try cerr << 1.*clock()/CLOCKS_PER_SEC<< "s\n";
template<typename T> void debug(string s, T x) {
	cerr<<"["<<s<<"] = [" << x << "]\n";
}
template<typename T, typename... Args> void debug(string s, T x, Args... args) {
	int t = 0;
	F(i, 0, (int)s.size()-1) if(s[i] == '(') t++;
	else if(s[i] == ')') t--;
	else if(s[i] == ',' && !t) {
		cerr<<"["<<s.substr(0, i)<<"] = [" << x << "] | ";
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
	while(c<'0'||c>'9') {
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c>='0'&&c<='9') {
		x=x*10+c-48;
		c = getchar();
	} return x *f;
}

const int _ = 2e5+5;
const int mod = 998244353;

int C, n, m;

vi d[_];

namespace part2 {
	// map<pii, int> hsh;
	// map<pii, int> sz;

	// int getsz(int u, int fa) {
	// 	if(sz.find({u, fa}) != sz.end()) return sz[{u, fa}];
	// 	int s = 1;
	// 	for(int v : d[u]) if(v != fa) {
	// 		s += getsz(v, u);
	// 	}
	// 	return sz[{u, fa}] = s;
	// }

	// int getvl(int w) {
	// 	unsigned int w2 = w;
	// 	w2 <<= 5;
	// 	w2 ^= 43591;
	// 	w2 >>= 3;
	// 	w2 <<= 7;
	// 	w2 ^= 5494547;
	// 	w2 >>= 3;
	// 	return w2%mod;
	// }

	// int gethsh(int u, int fa) {
	// 	if(hsh.find({u, fa}) != hsh.end()) return hsh[{u, fa}];
	// 	int res = 19437;
	// 	int lst = 0;
	// 	sort(d[u].begin(), d[u].end(), [&](int x, int y)->bool {
	// 		if(x == fa) return 0;
	// 		if(y == fa) return 1;
	// 		return gethsh(x, u) < gethsh(y, u);
	// 	});
	// 	for(int v : d[u]) if(v != fa) {
	// 		int w = gethsh(v, u);
	// 		lst ^= w;
	// 		res = (res + 1ll*getvl(lst)*w%mod) % mod;
	// 	}
	// 	return hsh[{u, fa}] = res;
	// }

	map<pii, int> Mp[_];

	int chk(int rt, int u, int fau, int v, int fav) { // (u, fau)>(v, fav) 
		if(Mp[rt].find({u, v}) != Mp[rt].end()) return Mp[rt][{u, v}];
		// int w1 = gethsh(u, fau), w2 = gethsh(v, fav);
		// if(w1 == w2) return Mp[{u, fau, v, fav}] = 2;
		// sort(d[u].begin(), d[u].end(), [&](int x, int y)->bool {
		// 	if(x == fau) return 0;
		// 	if(y == fau) return 1;
		// 	int w = chk(x, u, y, u);
		// 	if(w == 2) return x < y;
		// 	return w;
		// });
		// sort(d[v].begin(), d[v].end(), [&](int x, int y)->bool {
		// 	if(x == fav) return 0;
		// 	if(y == fav) return 1;
		// 	int w = chk(x, v, y, v);
		// 	if(w == 2) return x < y;
		// 	return w;
		// });
		int len1 = (int)d[u].size()-(fau!=0), len2 = (int)d[v].size()-(fav!=0);
		F(j, 0, min(len1, len2)-1) {
			assert(d[u][j]!=fau);
			assert(d[v][j]!=fav);
			int w = chk(rt, d[u][j], u, d[v][j], v);
			if(w==1) return Mp[rt][{u, v}]=1;
			else if(w == 0) return Mp[rt][{u, v}]=0;
		}
		// assert(len1 !=len2);
		return Mp[rt][{u, v}] = (len1==len2)?2:(len1>len2);
	}

	int fa[_];

	void dfs(int u, int fa, int rt) {
		part2::fa[u] = fa;
		for(int v : d[u]) if(v!=fa) {
			dfs(v, u, rt);
		}
		sort(d[u].begin(), d[u].end(), [&](int x, int y)->bool {
			if(x == fa) return 0;
			if(y == fa) return 1;
			int w = chk(rt, x, u, y, u);
			if(w == 2) return x < y;
			return w;
		});
	}

	// vector<pii> A[_];

	// int rtt[2005][2005];

	void solve() {
		n = ri();
		F(i, 1, n) d[i].clear();
		F(i, 1, n - 1) {
			int u = ri(), v = ri();
			d[u].pb(v), d[v].pb(u);
		}
		vector<pii> A;
		F(rt, 1, n) Mp[rt].clear();
		m = ri();
		while(m--) {
			int s = ri(), t = ri(), ox = ri(), oy = ri(), r = ri();
			dfs(s, 0, s);
			int res = 1;
			F(i, 1, n) if(chk(s, i, fa[i], t, fa[t]) == 1) res++;
	 		int ans = res<=r;
			printf("%d\n", ans);
			if(m%100==0) Debug(m);
		}
	}
}

namespace part1 {
	int dep[_], sz[_], hson[_], top[_], fa[_];
	void dfs(int u, int fa) {
		dep[u] = dep[fa] + 1;
		hson[u] = 0;
		sz[u] = 1;
		part1::fa[u] = fa;
		for(int v : d[u]) if(v != fa) {
			dfs(v, u);
			sz[u] += sz[v];
			if(sz[hson[u]] < sz[v]) hson[u] = v;
		}
	}
	void dfs2(int u, int tf) {
		top[u] = tf;
		if(hson[u]) dfs2(hson[u], tf);
		for(int v : d[u]) if(!top[v]) dfs2(v, v);
	}
	int Lca(int u, int v) {
		while(top[u]^top[v]) {
			if(dep[top[u]]<dep[top[v]]) swap(u, v);
			u = fa[top[u]];
		} return dep[u]<dep[v]?u:v;
	}
	void solve() {
		n = ri();
		F(i, 1, n) d[i].clear(), top[i] = 0;
		F(i, 1, n - 1) {
			int u = ri(), v = ri();
			d[u].pb(v), d[v].pb(u);
		}
		dfs(1, 0);
		dfs2(1, 1);
		int Rt = 1;
		F(i, 1, n) if(d[i].size() == n - 1) Rt = i;
		m = ri();
		while(m--) {
			int s = ri(), t = ri(), ox = ri(), oy = ri(), r = ri();
			if(C == 1) {
				vi A, B;
				if(s != Rt && t != Rt) {
					A=B={s, Rt, t};
				} else if(s == Rt && t == Rt) {
					A=B={Rt};
				} else if((s==Rt && t != Rt)) {
					A=B={Rt, t};
				} else if(s != Rt && t == Rt) {
					A=B={Rt, s};
				}
				if(!ox) A = {s};
				if(!oy) B = {t};
				int res = 0;
				for(int x : A) for(int y : B) {
					if(x == y) res += (1<=r);
					else if(x == Rt) res+=(2<=r);
					else if(y == Rt) res+=(2<=r);
					else res += (3<=r);
				}
				printf("%d\n", res);
			} else {
				if(!ox && !oy) {
					if(s==t) puts("1");
					else puts("0");
				} else if(ox != 1 || oy != 1) {
					puts("1");
				}
				else {
					int w = dep[s]+dep[t]-(dep[Lca(s, t)]*2)+1;
					printf("%d\n", w);
				}
			}
		}
	}
}

// namespace part3 {
// 	map<pii, int> Mp;
// 	int chk(int u, int fau, int v, int fav) { // (u, fau)>(v, fav) 
// 		if(Mp.find({u, v}) != Mp.end()) return Mp[{u, v}];
// 		int len1 = (int)d[u].size()-(fau!=0), len2 = (int)d[v].size()-(fav!=0);
// 		// sort(d[u].begin(), d[u].end(), [&](int x, int y)->bool {
// 		// 	if(x == fau) return 0;
// 		// 	if(y == fau) return 1;
// 		// 	int w = chk(x, u, y, u);
// 		// 	if(w == 2) return x < y;
// 		// 	return w;
// 		// });
// 		// sort(d[v].begin(), d[v].end(), [&](int x, int y)->bool {
// 		// 	if(x == fav) return 0;
// 		// 	if(y == fav) return 1;
// 		// 	int w = chk(x, v, y, v);
// 		// 	if(w == 2) return x < y;
// 		// 	return w;
// 		// });
// 		if(!len1 && !len2) return 2;
// 		if(!len1) return 0;
// 		if(!len2) return 1;
// 		int mx1 = d[u][0], mx2 = d[v][0];
// 		if(mx1 == fau) {
// 			assert(1<d[u].size());
// 			mx1 = d[u][1];
// 		}
// 		if(mx2 == fav) {
// 			assert(1<d[v].size());
// 			mx2 = d[v][1];
// 		}
// 		for(int x : d[u]) if(x!=fau&&chk(x, u, mx1, u) == 1) {
// 			mx1 = x;
// 		}
// 		for(int x : d[v]) if(x!=fav&&chk(x, v, mx2, v) == 1) {
// 			mx2 = x;
// 		}
// 		return chk(mx1, u, mx2, v);
// 		// F(j, 0, min(len1, len2)-1) {
// 		// 	assert(d[u][j]!=fau);
// 		// 	assert(d[v][j]!=fav);
// 		// 	int w = chk(d[u][j], u, d[v][j], v);
// 		// 	if(w==1) return Mp[{u, v}]=1;
// 		// 	else if(w == 0) return Mp[{u, v}]=0;
// 		// }
// 		// return Mp[{u, v}] = (len1==len2)?2:(len1>len2);
// 	}
// 	void solve() {
// 		n = ri();
// 		F(i, 1, n) d[i].clear();
// 		F(i, 1, n - 1) {
// 			int u = ri(), v = ri();
// 			d[u].pb(v), d[v].pb(u);
// 		}
// 		m = ri();
// 		while(m--) {
// 			int s = ri(), t = ri(), ox = ri(), oy = ri(), r = ri();
// 			if(s == t) {
// 				puts("1");
// 				continue;
// 			}
// 			bool flg = 0;
// 			for(int v : d[s]) if(v == t) {
// 				flg = 1;
// 				break;
// 			}
// 			if(!flg) {
// 				puts("0");
// 				continue;
// 			}
// 			Debug(s, t);
// 			Mp.clear();
// 			for(int v : d[s]) if(v != t && chk(v, s, t, s) == 1) {
// 				flg = 0;
// 				break;
// 			}
// 			if(flg) puts("1");
// 			else puts("0");
// 			// if(m%10==0) 
// 				Debug(m);
// 		}
// 	}
// }

signed main() {
	// Mry;
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	C = ri();
	if(C<=2) part1::solve();
	else 
	// if(C>=5&&C<=8) 
		{
			part2::solve();
		}
	// else 
	// part3::solve();
	Try;
	return 0;
}