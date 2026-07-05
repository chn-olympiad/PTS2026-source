#include <bits/stdc++.h>
#include "starmap.h"
auto ckmin = [](auto& lhs, const auto& rhs) {
	return rhs < lhs ? lhs = rhs, true : false;
};
auto ckmax = [](auto& lhs, const auto& rhs) {
	return lhs < rhs ? lhs = rhs, true : false;
};
auto binarySearch = [](auto lo, auto up, auto&& pred) {
	lo--, up++;
	while (lo + 1 < up) {
		auto mid = (lo + up) >> 1;
		(pred(mid) ? up : lo) = mid;
	}
	return up;
};
#define F(i, j, k) for (int i = (j); i <= (k); i++)
#define DF(i, j, k) for (int i = (j); i >= (k); i--)
#define fir(i, j, k) for (int i = (j); i < (k); i++)
#define all(x) begin(x), end(x)
#define all1(x) begin(x) + 1, end(x)
#define Range(x, l, r) begin(x) + l, begin(x) + r + 1
#define MP(...) make_pair(__VA_ARGS__)
#define sz(x) int(x.size())
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using uint = unsigned;
using lf = double;
using i128 = __int128_t;
using u128 = unsigned __int128_t;
using pii = pair<int, int>;
using vi = vector<int>;
#define vla vector
#define pb emplace_back
template <typename T1, typename T2>
ostream& operator << (ostream& os, pair<T1, T2> a) {
	return os << "(" << a.first << ", " << a.second << ")";
}
template <typename T>
ostream& operator << (ostream& os, vla<T> a) {
	os << "{";
	fir (i, 0, sz(a)) {
		os << (i == 0 ? "" : ", ");
		os << a[i];
	}
	return os << "}";
}
#ifdef LOCAL
void debugg(auto&& ... x) {
	int tot = 0;
	((cerr << (tot++ ? ", " : "") << x), ...);
}
#define debug(...) cerr << "#" << __LINE__ << ": {", debugg(#__VA_ARGS__), cerr << "} = {", debugg(__VA_ARGS__), cerr << "}\n"
#else
#define debug(...) void(0)
#endif

void init(int c, int t) {

}

int S(int x) {
	return x * (x + 1) / 2;
}
mt19937 rng;
int Rnd(int l, int r) {
	return l + rng() % (r - l + 1);
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	if (k == 2) {
		report(n * (n - 1) / 2);
		vla<vi> mk(n + 1, vi(n + 1));
		fir (i, 0, m) {
			mk[u[i]][v[i]] = mk[v[i]][u[i]] = true;
		}
		F (i, 1, n) F (j, i + 1, n) {
			if (!mk[i][j]) {
				invert({i, j});
			}
		}
		return;
	}
	if (n <= 18) {
		vla<vi> f(n + 1, vi(n + 1));
		fir (i, 0, m) {
			f[u[i]][v[i]] = f[v[i]][u[i]] = true;
		}
		vi cur(k + 1);
		const int O = k * (k - 1) / 2;
		vla<vi> opt;
		auto upd = [&](int x, int y) {
			f[x][y] ^= 1;
			f[y][x] ^= 1;
		};
		auto calc = [&]() {
			int res = 0;
			F (i, 1, n) {
				F (j, i + 1, n) {
					res += f[i][j];
					// #ifdef LOCAL
					// 	assert(f[i][j] == f[j][i]);
					// #endif
				}
			}
			return res;
		};
		int tot = 0;
		F (_, 1, 300) {
			bool fl = false;
			int res = 0;
			tot = 0;
			auto dfs = [&](auto&& dfs, int dep) -> void {
				if (dep == k + 1) {
					if (2 * res - O > 0) {
						opt.pb(vi(all1(cur)));
						F (i, 1, k) {
							F (j, i + 1, k) {
								upd(cur[i], cur[j]);
							}
						}
						fl = true;
					}
					return;
				}
				int lst_res = res;
				vi ord;
				F (i, cur[dep - 1] + 1, n - (k - dep)) ord.pb(i);
				shuffle(all(ord), rng);
				// F (i, cur[dep - 1] + 1, n - (k - dep)) {
				for (int i : ord) {
					cur[dep] = i;
					F (j, 1, dep - 1) {
						if (!f[i][cur[j]]) {
							res++;
						}
					}
					dfs(dfs, dep + 1);
					if (fl) return;
					res = lst_res;
				}
			};
			dfs(dfs, 1);
			if (!fl && _ <= 100) {
				F (t, 1, 10) {
					_++;
					vi p(n);
					iota(all(p), 1);
					shuffle(all(p), rng);
					opt.push_back(vi(Range(p, 0, k - 1)));
					fir (i, 0, k) {
						fir (j, i + 1, k) {
							upd(p[i], p[j]);
						}					
					}
				}
			} else if (!fl) {
				break;
			}
			// cerr << calc() << "\n";
		}
		// cerr << "over\n";
		// debug(tot, n, k);
		// F (i, 1, n) {
		// 	F (j, i + 1, n) {
		// 		cerr << f[i][j] << " \n"[j == n];
		// 	}
		// }
		// exit(0);
		report(calc());
		for (const auto& h : opt) {
			invert(h);
		}
		return;
	}
	auto allone = bitset<501>();
	allone.set();
	vla<bitset<501>> f(n + 1), negf(n + 1, allone);
	vi deg(n + 1);
	fir (i, 0, m) {
		f[u[i]][v[i]] = f[v[i]][u[i]] = 1;
		deg[u[i]]++;
		deg[v[i]]++;
		negf[u[i]][v[i]] = negf[v[i]][u[i]] = 0;
	}
	vla<array<int, 3>> opt;
	if (k == 3) {
		auto upd = [&](int x, int y, int z) {
			int c = negf[x][y] + negf[y][z] + negf[x][z];
			if (c >= 2) {
				opt.push_back({x, y, z});
				deg[x] -= f[x][y]; deg[x] -= f[x][z];
				deg[y] -= f[y][x]; deg[y] -= f[y][z];
				deg[z] -= f[z][x]; deg[z] -= f[z][y];
				f[x].flip(y); f[y].flip(x); 
				f[x].flip(z); f[z].flip(x); 
				f[y].flip(z); f[z].flip(y); 
				negf[x].flip(y); negf[y].flip(x); 
				negf[x].flip(z); negf[z].flip(x); 
				negf[y].flip(z); negf[z].flip(y); 
				deg[x] += f[x][y]; deg[x] += f[x][z];
				deg[y] += f[y][x]; deg[y] += f[y][z];
				deg[z] += f[z][x]; deg[z] += f[z][y];
			}
		};
		F (_, 1, n * (n - 1) / 2) {
			bool found = false;
			F (x, 1, n) {
				if (deg[x] <= n - 3) {
					found = true;
					int p = negf[x]._Find_first();
					while (p == 0 || p == x) p = negf[x]._Find_next(p);
					int pp = negf[x]._Find_next(p);
					while (pp == x) pp = negf[x]._Find_next(pp);
					upd(x, p, pp);
				}
			}
			if (!found) break;
		}
		int res = 0;
		F (i, 1, n) {
			F (j, i + 1, n) {
				res += f[i][j];
			}
		}
		report(res);
		for (auto [x, y, z] : opt) {
			invert({x, y, z});
		}
		return;
	}
}