#include "starmap.h"
#include <bits/stdc++.h>

#define fir first
#define sec second

#define L(i, j, k) for (int i = (j); i <= (k); ++i)
#define R(i, j, k) for (int i = (j); i >= (k); --i)

#define mkp make_pair
#define epb emplace_back
#define All(a) begin(a), end(a)
#define mem(a, x) memset(a, x, sizeof(a))
#define sz(a) (int)(a.size())

using namespace std;

using ui = unsigned int;
using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;

template<typename T>
void chkmin(T &x, T y) {
	if (x > y) x = y;
}
template<typename T>
void chkmax(T &x, T y) {
	if (x < y) x = y;
}

const int kN = 505;

int n, m, k, p;

bitset<kN> G[kN], A[kN];
int deg[kN];

void init(int c, int t) {
	
}

namespace task0 {

void main() {
	L(i, 1, n) {
		L(j, i + 1, n) {
			if (!G[i][j]) {
				vector<int> s;
				s.epb(i), s.epb(j);
				invert(s);
				// cerr << "? " << i << ' ' << j << '\n';
			}
		}
	}
}

}

namespace task1 {

void main() {
	vector<int> vec;
	L(i, 1, n) {
		if ((deg[i] & 1) != (n - 1 & 1)) {
			vec.epb(i);
		}
	}
	while (sz(vec)) {
		int x = vec.back(); vec.pop_back();
		int y = vec.back(); vec.pop_back();
		A[x][y] = A[y][x] = A[x][y] ^ 1;
	}
	L(i, 1, n) {
		G[i] ^= A[i];
	}
	L(i, 1, n - 2) {
		vector<int> vec;
		L(j, i + 1, n) {
			if (!G[i][j]) vec.epb(j);
		}
		while (sz(vec) >= 2) {
			int x = vec.back(); vec.pop_back();
			int y = vec.back(); vec.pop_back();
			vector<int> s{i, x, y};
			invert(s);
			G[x][y] = G[y][x] = G[x][y] ^ 1;
		}
	}
}

}

namespace task2 {

void opt(vector<int> s) {
	invert(s);
	bitset<kN> t;
	for (auto it : s) t[it] = 1;
	for (auto x : s) {
		G[x] ^= t;
		G[x][x] = 0;
	}
}

void rev(int u, int v) {
	G[u][v] = G[v][u] = G[u][v] ^ 1;
}

void opt4(vector<int> a) {
	// cerr << "opt4 : " << a[0] << ' ' << a[1] << ' ' << a[2]  << ' '<< a[3] << '\n';
	swap(a[2], a[3]) ;
	vector<int> s;
	L(i, 1, n) {
		if (i != a[0] && i != a[1] && i != a[2] && i != a[3]) {
			s.epb(i);
		}
	}
	s.resize(k - 2);
	L(i, 0, 3) {
		s.epb(a[i]), s.epb(a[(i + 1) % 4]);
		opt(s);
		s.pop_back(), s.pop_back();
	}
}

void main() {
	int ans = 0;
	if (!(k & 1)) {
		// cerr << "case 1\n";
		ans = n * (n - 1) / 2;
		if (!(k * (k - 1) / 2 & 1)) {
			if ((ans & 1) != (m & 1)) {
				--ans;
				rev(1, 2);
			}
		} else {
			if ((ans & 1) != (m & 1)) {
				vector<int> s;
				L(i, 1, k) s.epb(i);
				opt(s);
			}
		}
		vector<int> vec;
		L(i, 1, n) {
			deg[i] = G[i].count();
			if ((deg[i] & 1) != (n - 1 & 1)) {
				vec.epb(i);
			}
		}
		while (sz(vec)) {
			int x = vec.back(); vec.pop_back();
			int y = vec.back(); vec.pop_back();
			vector<int> s;
			L(i, 1, n) {
				if (i != x && i != y) s.epb(i);
			}
			s.resize(k - 1);
			s.epb(x), opt(s), s.pop_back();
			s.epb(y), opt(s);
		}
	} else {
		// cerr << "case 2\n";
		int t = 0;
		L(i, 1, n) {
			if ((deg[i] & 1) != (n - 1 & 1)) {
				++t;
			}
		}
		ans = n * (n - 1) / 2 - t / 2;
		if (!(k * (k - 1) / 2 & 1)) {
			// cerr << "case 2-1\n";
			if ((ans & 1) != (m & 1)) {
				if (t) {
					--ans;
					vector<int> vec;
					L(i, 1, n) {
						deg[i] = G[i].count();
						if ((deg[i] & 1) != (n - 1 & 1)) {
							vec.epb(i);
						}
					}
					while (sz(vec)) {
						int x = vec.back(); vec.pop_back();
						int y = vec.back(); vec.pop_back();
						if (sz(vec)) rev(x, y);
						else {
							int o = 0;
							L(i, 1, n) {
								if (i != x && i != y) o = i;
							}
							rev(o, x), rev(o, y);
						}
					}
					// cerr << "case 1\n";
				} else {
					ans -= 3;
					rev(1, 2), rev(1, 3), rev(2, 3);
					vector<int> vec;
					L(i, 1, n) {
						deg[i] = G[i].count();
						if ((deg[i] & 1) != (n - 1 & 1)) {
							vec.epb(i);
						}
					}
					while (sz(vec)) {
						int x = vec.back(); vec.pop_back();
						int y = vec.back(); vec.pop_back();
						rev(x, y);
					}
				}
			} else {
				vector<int> vec;
				L(i, 1, n) {
					deg[i] = G[i].count();
					if ((deg[i] & 1) != (n - 1 & 1)) {
						vec.epb(i);
					}
				}
				while (sz(vec)) {
					int x = vec.back(); vec.pop_back();
					int y = vec.back(); vec.pop_back();
					rev(x, y);
				}
			}
		} else if ((ans & 1) != (m & 1)) {
			// cerr << "case 2-2\n";
			vector<int> s;
			L(i, 1, k) s.epb(i);
			opt(s);
			vector<int> vec;
			L(i, 1, n) {
				deg[i] = G[i].count();
				if ((deg[i] & 1) != (n - 1 & 1)) {
					vec.epb(i);
				}
			}
			while (sz(vec)) {
				int x = vec.back(); vec.pop_back();
				int y = vec.back(); vec.pop_back();
				rev(x, y);
			}
		} else {
			vector<int> vec;
			L(i, 1, n) {
				deg[i] = G[i].count();
				if ((deg[i] & 1) != (n - 1 & 1)) {
					vec.epb(i);
				}
			}
			while (sz(vec)) {
				int x = vec.back(); vec.pop_back();
				int y = vec.back(); vec.pop_back();
				rev(x, y);
			}
		}
	}
	m = 0;
	L(i, 1, n) {
		deg[i] = G[i].count();
		assert((deg[i] & 1) == (n - 1 & 1));
		m += deg[i];
	}
	m /= 2;
	assert((m & 1) == (n * (n - 1) / 2 & 1));
	L(i, 1, n - 3) {
		/*
		cerr << i << ' ' << G[i].count() << ' ' << (n - 1) << '\n';
		L(j, 1, i - 1) {
			if (!G[i][j]) cerr << "??? " << j << '\n';
			assert(G[i][j]);
		}
		*/
		vector<int> vec;
		L(j, i + 1, n) {
			if (!G[i][j]) vec.epb(j);
		}
		assert(!(sz(vec) & 1));
		while (sz(vec)) {
			int x = vec.back(); vec.pop_back();
			int y = vec.back(); vec.pop_back();
			assert(!G[i][x] && !G[i][y]);
			int o;
			L(j, i + 1, n) {
				if (j != x && j != y) o = j;
			}
			opt4(vector<int>{i, x, y, o});
			assert(G[i][x] && G[i][y]);
		}
	}
}

}

void starmap(int _n, int _m, int _k, int _p, vector<int> u, vector<int> v) {
	n = _n, m = _m, k = _k, p = _p;
	L(i, 1, n) {
		G[i].reset();
		deg[i] = 0;
		A[i].reset();
	}
	L(i, 0, m - 1) {
		G[u[i]][v[i]] = G[v[i]][u[i]] = 1;
		++deg[u[i]], ++deg[v[i]];
		// G[u[i]].epb(v[i]), G[v[i]].epb(u[i]);
	}
	int ans = 0;
	if (!(k & 1)) {
		ans = n * (n - 1) / 2;
		if (!(k * (k - 1) / 2 & 1)) {
			if ((ans & 1) != (m & 1)) --ans;
		}
	} else {
		int t = 0;
		L(i, 1, n) {
			if ((deg[i] & 1) != (n - 1 & 1)) {
				++t;
			}
		}
		ans = n * (n - 1) / 2 - t / 2;
		if (!(k * (k - 1) / 2 & 1)) {
			if ((ans & 1) != (m & 1)) {
				if (t) --ans;
				else ans -= 3;
			}
		}
	}
	report(ans);
	if (k == 2) {
		task0::main();
	} else if (k == 3) {
		task1::main();
	} else if (p >= n * n + 5 * n) {
		task2::main();
	}
}
