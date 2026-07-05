#include <cstdint>
#include <iostream>
#include <vector>

#ifdef D
#include <algorithm>
#include <iomanip>
#endif

using u32 = uint32_t;
using u64 = uint64_t;
using i32 = int32_t;
using i64 = int64_t;

constexpr u32 mod = 998244353;
constexpr u64 mod64 = 998244353;

namespace bsdsdb {
	std::vector<u32> inv;
	class MI {
	private:
		u32 val;
	public:
		MI() : val(0) {}
		static MI raw(u32 x) {
			MI ret;
			ret.val = x;
			return ret;
		}
		MI(u32 x) : val(x < mod ? x : x % mod) {}
		MI(u64 x) : val(static_cast<u32>(x < mod64 ? x : x % mod64)) {}
		MI(i32 x) {
			if (x >= 0) {
				u32 y = static_cast<u32>(x);
				if (y < mod) {
					val = y;
				} else {
					val = y % mod;
				}
			} else {
				u32 y = static_cast<u32>(-x);
				if (y < mod) {
					val = y;
				} else {
					val = y % mod;
				}
				if (val) {
					val = mod - val;
				}
			}
		}
		u32 value() { return val; }
		static void init() {
			inv.resize(5001);
			inv[1] = 1;
			for (u32 i = 2; i <= 5000; ++i) {
				inv[i] = static_cast<u32>(static_cast<u64>(mod - mod / i) * inv[mod % i] % mod64);
			}
		}
		const MI operator+(const MI y) const {
			MI ret = raw(val + y.val);
			if (ret.val >= mod) {
				ret.val -= mod;
			}
			return ret;
		}
		const MI operator*(const MI y) const { return MI(static_cast<u64>(val) * y.val); }
		MI &operator+=(const MI y) {
			val += y.val;
			if (val >= mod) {
				val -= mod;
			}
			return *this;
		}
		MI &operator*=(const MI y) {
			val = static_cast<u32>(static_cast<u64>(val) * y.val % mod64);
			return *this;
		}
		const MI operator/(const MI y) const {
			return *this * inv[y.val];
		}
		friend std::ostream &operator<<(std::ostream &out, const MI x) {
			out << x.val;
			return out;
		}
	};
	using val_t = MI;
	std::vector<val_t> operator*(const std::vector<val_t> &x, const std::vector<val_t> &y) {
		std::vector<val_t> ret(x.size() + y.size() - 1, MI::raw(0));
		for (u32 i = 0; i < x.size(); ++i) {
			for (u32 j = 0; j < y.size(); ++j) {
				ret[i + j] += x[i] * y[j];
			}
		}
		return ret;
	}
	class Tree {
	private:
		u32 V;
		std::vector<std::vector<u32>> e;
		std::vector<u32> par, sz, hgt;
		std::vector<std::vector<val_t>> f, gp, gs, g;
		void delpar(u32 x) {
			auto it = e[x].begin();
			while (it != e[x].end() && *it != par[x]) {
				++it;
			}
			if (it != e[x].end()) {
				e[x].erase(it);
			}
			for (u32 i : e[x]) {
				par[i] = x;
				delpar(i);
			}
		}
		void calsz(u32 x) {
			sz[x] = 1, hgt[x] = 1;
			for (u32 i : e[x]) {
				calsz(i);
				sz[x] += sz[i];
				if (hgt[i] + 1 > hgt[x]) {
					hgt[x] = hgt[i] + 1;
				}
			}
		}
		void dp(u32 x) {
			if (e[x].empty()) {
				#ifdef D
				std::cerr << x << " leaf" << std::endl;
				#endif
				f[x].resize(2);
				f[x][0] = MI::raw(0), f[x][1] = MI::raw(1);
				return;
			}
			for (u32 i : e[x]) {
				dp(i);
			}
			#ifdef D
			std::cerr << "dping node " << x << std::endl;
			#endif
			// gp
			for (auto it = e[x].begin(); it != e[x].end(); ++it) {
				u32 i = *it;
				if (it == e[x].begin()) {
					gp[i] = f[i];
				} else {
					gp[i] = gp[*std::prev(it)] * f[i];
				}
			}
			// gs
			for (auto it = std::prev(e[x].end()); it != std::prev(e[x].begin()); --it) {
				u32 i = *it;
				if (it == std::prev(e[x].end())) {
					gs[i] = f[i];
				} else {
					gs[i] = gs[*std::next(it)] * f[i];
				}
			}
			// g
			for (auto it = e[x].begin(); it != e[x].end(); ++it) {
				u32 i = *it;
				if (it == e[x].begin() && it == std::prev(e[x].end())) {
					g[i].assign(1, MI::raw(1));
				} else if (it == e[x].begin()) {
					g[i] = gs[*std::next(it)];
				} else if (it == std::prev(e[x].end())) {
					g[i] = gp[*std::prev(it)];
				} else {
					g[i] = gs[*std::next(it)] * gp[*std::prev(it)];
				}
			}
			// f
			f[x].resize(hgt[x] + 1);
			for (u32 L = 2; L <= hgt[x]; ++L) {
				for (u32 i : e[x]) {
					if (L - 1 > hgt[i]) {
						continue;
					}
					for (u32 S = 0; S < g[i].size(); ++S) {
						f[x][L] += f[i][L - 1] * g[i][S] * (L - 1) / (S + L - 1);
					}
				}
			}
			#ifdef D
			for (u32 L = 2; L <= hgt[x]; ++L) {
				std::cerr << "f(" << x << "," << L << ")=" << f[x][L] << std::endl;
			}
			for (u32 i : e[x]) {
				for (u32 S = 0; S < g[i].size(); ++S) {
					std::cerr << "g(" << x << "," << i << "," << S << ")=" << g[i][S] << std::endl;
				}
			}
			#endif
		}
	public:
		Tree(u32 _v) : V(_v), e(_v, std::vector<u32>()), par(_v), sz(_v, 0), hgt(_v, 0), 
				f(_v, std::vector<val_t>()), gp(_v, std::vector<val_t>()),
				gs(_v, std::vector<val_t>()), g(_v, std::vector<val_t>()) { par[0] = -1; }
		void read() {
			for (u32 i = 0; i < V - 1; ++i) {
				u32 u, v;
				std::cin >> u >> v;
				--u, --v;
				e[u].emplace_back(v);
				e[v].emplace_back(u);
			}
		}
		val_t ans() {
			delpar(0);
			calsz(0);
			dp(0);
			val_t ret = 0;
			for (u32 s = 1; s < V; ++s) {
				u32 x = par[s];
				val_t prob = 0;
				for (u32 L = 1; L <= hgt[s]; ++L) {
					for (u32 S = 0; S < g[s].size(); ++S) {
						prob += f[s][L] * g[s][S] * S / (S + L);
					}
				}
				#ifdef D
				std::cerr << x << "-" << s << " light prob=" << prob << std::endl;
				#endif
				ret += prob * sz[s];
			}
			return ret;
		}
	};
	void slv() {
		u32 n;
		std::cin >> n;
		Tree t(n);
		t.read();
		std::cout << t.ans() << std::endl;
	}
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
        #ifdef D
        std::cerr << std::fixed << std::setprecision(6);
        #endif
	bsdsdb::MI::init();
	u32 c, T;
	std::cin >> c >> T;
	while (T--) {
		bsdsdb::slv();
	}
	return 0;
}
