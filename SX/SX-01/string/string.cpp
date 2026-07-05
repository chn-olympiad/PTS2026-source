#include <bits/stdc++.h>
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
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using uint = unsigned;
using lf = double;
using i128 = __int128_t;
using u128 = unsigned __int128_t;
using vi = vector<int>;
using pii = pair<int, int>;
#define vla vector
#define pb emplace_back
#define all(x) begin(x), end(x)
#define all1(x) begin(x) + 1, end(x)
#define Range(x, l, r) begin(x) + l, begin(x) + r + 1
#define sz(x) int(x.size())
template <typename T1, typename T2>
ostream& operator << (ostream& os, pair<T1, T2> t) {
	return os << "(" << t.first << ", " << t.second << ")";
}
template <typename T>
ostream& operator << (ostream& os, vla<T> a) {
	os << "{";
	for (int i = 0; i < sz(a); i++) {
		if (i) os << ", ";
		os << a[i];
	} return os << "}";
}
#ifdef LOCAL
void debugg(auto&& ... x) {
	int tot = 0;
	((cerr << ((tot++) ? ", " : "") << x), ...);
}
#define debug(...) cerr << "#" << __LINE__ << ": {", debugg(#__VA_ARGS__), cerr << "} = {", debugg(__VA_ARGS__), cerr << "}\n"
#else
#define debug(...) void(0)
#endif

namespace bf {
	void solve() {
		int n, k; cin >> n >> k;
		string s; cin >> s;
		for (int len = n; len <= 15; len++) {
			string tmp;
			fir (state, 0, 1 << len) {
				tmp.clear();
				fir (j, 0, len) {
					tmp += char('0' + (state >> j & 1));
				}
				if (tmp.find(s) != string::npos) {
					int res = 0;
					fir (l, 0, len) fir (r, l, len) {
						if (tmp.substr(l, r - l + 1) < s) res++;
					}
					if (res == k) {
						cout << tmp << "\n";
						return;
					}
				}
			}
		}
		cout << "Impossible\n"; return;
	}
}
int n, k; string s;
void read() {
	cin >> n >> k >> s;
}
namespace B {
	int dp[3010], val[3010], where[3010];
	void solve() {
		F (i, 1, k) {
			val[i] = 0;
			F (j, 1, min(i, n - 1)) {
				val[i] += i - j + 1;
			}
		}
		int res = val[n];
		if (res > k) {
			cout << "Impossible\n"; return;
		}
		memset(dp, 0x3f, sizeof dp);
		F (i, n, k) {
			if (val[i] <= k) {
				dp[val[i]] = i;
				where[val[i]] = i;
			}
		}
		F (i, val[n], k) {
			for (int j = 1; j <= k && i + val[j] <= k; j++) {
				if (ckmin(dp[i + val[j]], dp[i] + j + 1)) {
					where[i + val[j]] = j;
				}
			}
		}
		if (dp[k] > 1e9) {
			cout << "Impossible\n"; return;
		}
		auto print = [&](auto&& print, int p) -> void {
			if (!p) return;
			int nxt = p - val[where[p]];
			print(print, nxt);
			if (nxt) {
				cout << "1";
			}
			F (i, 1, where[p]) cout << "0";
		};
		print(print, k);
		cout << "\n";
	}
}
int S(int x) {
	return x * (x + 1) / 2;
}
namespace C {
	bool dp[80][80][2010][2];
	int where[80][80][2010][2];
	void solve() {
		memset(dp, 0, sizeof dp);
		dp[0][0][0][0] = dp[0][0][0][1] = true;
		F (i, 0, 79) {
			F (j, 0, i) {
				F (c, 0, k) {
					if (dp[i][j][c][1])
					F (t, 1, 79 - i) {
						int cnt = S(t) + t * i;
						if (c + cnt <= k) {
							dp[i + t][j][c + cnt][0] = true;
							where[i + t][j][c + cnt][0] = t;
						}
					}
					if (dp[i][j][c][0])
					F (t, 1, 79 - i) {
						int p = min(n - 1, t);
						int cnt = S(p) + p * i;
						if (p < t) {
							cnt += (n - 1) * (t - p);
						}
						if (c + cnt <= k) {
							dp[i + t][max(j, t)][c + cnt][1] = true;
							where[i + t][max(j, t)][c + cnt][1] = t << 10 | j;
						}
					}
				}
			}			
		}
		auto print = [&](auto&& print, int i, int j, int c, int lst) -> void {
			#ifdef LOCAL
				assert(dp[i][j][c][lst]);
			#endif
			if (i == 0) {
				#ifdef LOCAL
					assert(j == 0);
					assert(c == 0);
				#endif
				return;
			}
			int t = where[i][j][c][lst];
			if (lst == 0) {
				int lst_i = i - t;
				int cnt = S(t) + t * lst_i;
				F (_, 1, t) cout << "0";
				print(print, lst_i, j, c - cnt, 1);
			} else {
				int lst_j = t & ((1 << 10) - 1);
				t >>= 10;
				int lst_i = i - t;
				int p = min(n - 1, t);
				int cnt = S(p) + p * lst_i;
				if (p < t) {
					cnt += (n - 1) * (t - p);
				}
				F (_, 1, t) cout << "1";
				print(print, lst_i, lst_j, c - cnt, 0);
			}
		};
		F (i, 0, 79) {
			F (j, 0, i) {
				if (j >= n && (dp[i][j][k][0] || dp[i][j][k][1])) {
					if (dp[i][j][k][0]) {
						print(print, i, j, k, 0);
					} else {
						print(print, i, j, k, 1);
					}
					cout << "\n";
					return;
				} 
			}
		}
		cout << "Impossible\n";
	}
}
namespace D {
	bool dp[141][2010][2][2][2];
	int where[141][2010][2][2][2];
	void solve() {
		read();
		if (count(all(s), '0') == n) {
			B::solve(); return;
		}
		int cur = 0;
		fir (i, 0, n) {
			if (s[i] == '1') continue;
			int j = i;
			while (j < n && s[j] == '0') j++;
			int c = j - i;
			cur += S(c);
			i = j - 1;
		}
		int zero = count(all(s), '0');
		int one = n - zero;
		if (cur > k) {
			cout << "Impossible\n"; return;
		}
		memset(dp, 0, sizeof dp);
		dp[0][0][0][0][0] = dp[0][0][0][1][0] = true;
		F (i, 0, 140) {
			F (j, 0, k) {
				F (x, 0, 1) {
					F (y, 0, 1) {
						if (y == 0) {
							if (dp[i][j][x][y][0])
							F (t, 1, min(59, 140 - i)) { // ny = 1
								dp[i + t][j][x][y ^ 1][t >= one] = true;
								where[i + t][j][x][y ^ 1][t >= one] = t;
							}
						} else {
							F (p, 0, 1) if (dp[i][j][x][y][p])
							F (t, 1, min(70, 140 - i)) {
								int cnt = S(t) + t * i;
								int o = min(t, zero - 1);
								if (o > 0) {
									cnt -= o * i;
								}
								bool nx = x;
								if (p && t >= zero) {
									nx = true;
									cnt -= i - one + 1;
								}
								if (j + cnt <= k) {
									dp[i + t][j + cnt][nx][y ^ 1][0] = true;
									where[i + t][j + cnt][nx][y ^ 1][0] = (t << 2) | (x << 1) | p;
								}
							}
						}
					}
				}
			}
		}
		auto print = [&](auto&& print, int i, int j, int x, int y, int p) -> void {
			if (!i) return;
			if (y == 1) {
				int t = where[i][j][x][y][p];
				F (_, 1, t) cout << "1";
				print(print, i - t, j, x, 0, 0);
			} else {
				int qwq = where[i][j][x][y][p];
				int t = qwq >> 2;
				int lst_x = (qwq & 2) >> 1;
				int lst_p = qwq & 1;
				int lst_i = i - t;
				F (_, 1, t) cout << "0";
				int cnt = S(t) + t * lst_i;
				int o = min(t, zero - 1);
				if (o > 0) {
					cnt -= o * lst_i;
				}
				if (lst_p && t >= zero) {
					cnt -= lst_i - one + 1;
				}
				print(print, i - t, j - cnt, lst_x, 1, lst_p);
			}
		};
		F (i, 0, 140) {
			F (y, 0, 1) F (p, 0, 1) {
				if (dp[i][k][1][y][p]) {
					// cout << i << "\n";
					print(print, i, k, 1, y, p);
					cout << "\n";
					return;
				}
			}
		}
		cout << "Impossible\n";
	}
}
int main() {
	freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int test_id, T; cin >> test_id >> T;
	if (test_id <= 3) {
		// cerr << "bf\n";
		while (T--) bf::solve(); 
		return 0;
	}
	if (4 <= test_id && test_id <= 6) {
		// cerr << "B\n";
		while (T--) { read(); B::solve(); }
		return 0;
	}
	if (7 <= test_id && test_id <= 9) {
		// cerr << "C\n";
		while (T--) { read(); C::solve(); }
		return 0;
	}
	if (10 <= test_id && test_id <= 12) {
		// cerr << "D\n";
		while (T--) D::solve();
		return 0;
	}
	return 0;
}