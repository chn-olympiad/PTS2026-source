#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;
typedef unsigned char uchar;

namespace {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())

	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }

	// mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
	mt19937 rnd(16516421);
	inline ll get_rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rnd); }
	inline ll get_rnd_w(ll l, ll r, ll t) {
		ll res = get_rnd(l, r);
		while (t > 0) Max(res, get_rnd(l, r)), --t;
		while (t < 0) Min(res, get_rnd(l, r)), ++t;
		return res;
	}
}

struct Bitset {
	std::vector<uint64_t> b;
	Bitset(int n) {b.resize((n + 63) >> 6);}
	void resize(int n) {b.resize((n + 63) >> 6);}
	void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
	void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
	int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
	void operator^=(const Bitset &B) {
		for (size_t i = 0; i < b.size(); i++)
			b[i] ^= B.b[i];
	}
	int count() {
		int r = 0;
		for (size_t i = 0; i < b.size(); i++)
			r += __builtin_popcountll(b[i]);
		return r;
	}
};

constexpr int fn = 500, fm = 125000;
constexpr int N = fn + 10, M = fm + 10;

int tp, T;

void init(int c, int t) {
	tp = c, T = t;
    return;
}

int n, m, kn, lim; uchar e[N][N];
int id[N][N], id_l, U[M], V[M];
void init_id() {
	id_l = 0;
	for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) {
		id[i][j] = id[j][i] = id_l++;
		U[id[i][j]] = i, V[id[i][j]] = j;
	}
	return;
}

uchar b[M];

namespace Sub1 {
	bitset<N> lb[N]; set<int> P[N];
	bitset<N> G[262144];
	void doit() {
		for (int i = 0; i < id_l; ++i) lb[i].reset(), P[i].clear();

		vector<int> valids;
		for (int p = 0; p < (1 << n); ++p) if (__builtin_popcount(p) == kn) {
			valids.push_back(p);
			G[p].reset();
			for (int i = 1; i <= n; ++i) if (p >> (i - 1) & 1) {
				for (int j = i + 1; j <= n; ++j) if (p >> (j - 1) & 1) {
					G[p].set(id[i][j]);
				}
			}

			set<int> Q; Q.insert(p);
			bitset<N> F = G[p];
			for (int i = 0; i < id_l; ++i) if (F.test(i)) {
				if (lb[i].none()) {
					lb[i] = F;
					P[i] = Q;
					// cerr bug(p) bug(i) << endl;
					break;
				}
				F ^= lb[i];
				for (int u : P[i]) {
					if (Q.count(u)) Q.erase(u);
					else Q.insert(u);
				}
			}
		}

		bitset<N> E;
		E.reset();
		for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) E[id[i][j]] = e[i][j];

		rnd = mt19937(16516421);
		bitset<N> F = E;
		pair<int, int> z{F.count(), 0};
		for (int i = 0; i < id_l; ++i) {
			if (!F.test(i) && lb[i].any()) F ^= lb[i];
			Max(z, {F.count(), i + 1});
		}

		// double t = 0.997;
		// while (t > ) {
		// 	t *= 0.997;
		// }

		pair<int, int> z1{F.count(), 0};
		for (int _ = 1; _ <= 1000; ++_) {
			int i = get_rnd(0, siz(valids) - 1);
			F ^= G[valids[i]];
			Max(z1, {F.count(), _});
		}

		// rnd.reset();
		rnd = mt19937(16516421);
		report(z.first);
		set<int> Q;
		F = E;
		for (int i = 0; i < z.second; ++i) {
			if (!F.test(i) && lb[i].any()) {
				F ^= lb[i];
				for (int u : P[i]) {
					if (Q.count(u)) Q.erase(u);
					else Q.insert(u);
				}
			}
		}
		for (int _ = 1; _ <= z1.second; ++_) {
			int i = get_rnd(0, siz(valids) - 1);
			F ^= G[valids[i]];
			if (Q.count(valids[i])) Q.erase(valids[i]);
			else Q.insert(valids[i]);
		}
		for (int p : Q) {
			// cerr bug(p) << endl;
			vector<int> vec;
			for (int i = 1; i <= n; ++i) if (p >> (i - 1) & 1) vec.push_back(i);
			invert(vec);
		}
		return;
	}
} // namespace Sub1

// namespace Sub1 {
// 	void doit() {
// 		for ()
// 	}
// } // namespace Sub1

namespace Sub2 {
	void oper(int u, int v) {
		if (u > v) swap(u, v);
		// #warning assert
		// assert(u > 1 && v > 1);
		e[1][u] ^= 1, e[1][v] ^= 1, e[u][v] ^= 1;
		b[id[u][v]] ^= 1;
		return;
	}
	void doit() {
		for (int i = 0; i < id_l; ++i) b[i] = 0;
		
		for (int i = 2; i <= n; ++i) {
			for (int j = i + 1; j <= n; ++j) if (!e[i][j]) {
				oper(i, j);
			}
		}

		vector<int> P;
		for (int i = 2; i <= n; ++i) if (!e[1][i]) P.push_back(i);
		while (siz(P) >= 2) {
			int u = P.back(); P.pop_back();
			int v = P.back(); P.pop_back();
			oper(u, v);
		}

		int cnt = 0;
		for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) if (e[i][j]) ++cnt;
		report(cnt);
		for (int i = 0; i < id_l; ++i) if (b[i]) {
			// cerr bug(U[i]) bug(V[i]) << endl;
			// #warning assert
			// assert(U[i] > 1 && V[i] > 1 && U[i] != V[i]);
			invert({1, U[i], V[i]});
		}
		return;
	}
} // namespace Sub2

// namespace Sub3 {
// 	int s; uchar inner;
// 	void oper(int u, int v) {
// 		if (u > v) swap(u, v);
// 		b[id[u][v]] ^= 1;
// 		e[u][v] ^= 1;
// 		for (int k = 1; k <= s; ++k) e[k][u] ^= 1, e[k][v] ^= 1;
// 		inner ^= 1;
// 		return;
// 	}
// 	vector<vector<int>> spec;
// 	void doit() {
// 		s = kn - 2;
// 		inner = 0;
// 		for (int i = s + 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) if (!e[i][j]) oper(i, j);
		
// 		spec.clear();
// 		if (~kn & 1) {
// 			for (int k = 1; k <= s; ++k) {
// 				uchar last = 0;
// 				for (int i = s + 1; i <= n - s; ++i) if (!e[k][i]) {
// 					e[k][i] ^= 1, last ^= 1;

// 					vector<int> vec;
// 					vec.clear(), vec.push_back(k), vec.push_back(i);
// 					for (int j = n - s + 1; j <= n; ++j) vec.push_back(j);
// 					spec.push_back(vec);
// 					for (int u : vec) for (int v : vec) if (u != k && v != k && u < v) b[id[u][v]] ^= 1;
// 					inner ^= 1;
// 				}
// 				for (int i = n - s + 1; i <= n; ++i) e[k][i] ^= last;
// 			}

// 			for (int i = 1; i <= s; ++i) for (int j = i + 1; j <= s; ++j) e[i][j] ^= inner;
// 			int cnt = 0;
// 			for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) {
// 				cnt += e[i][j];
// 				// if (!e[i][j]) cerr bug(i) bug(j) << endl;
// 			}
// 			report(cnt);
// 		}
// 		else {

// 		}

// 		return;
// 	}
// } // namespace Sub3

void starmap(int _n, int _m, int _kn, int _lim, std::vector<int> u,
    std::vector<int> v) {
	n = _n, m = _m, kn = _kn, lim = _lim;
	// #warning cerr
	// cerr bug(n) bug(m) bug(kn) bug(lim) bug(n * (n - 1) / 2) << endl;
	for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) e[i][j] = 0;
	init_id();
	for (int i = 0; i < m; ++i) e[u[i]][v[i]] = e[v[i]][u[i]] = 1;

	// #warning Subtask
	if (kn == 3) Sub2::doit();
	else Sub1::doit();
    return;
}
