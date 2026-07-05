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

int test_id;
constexpr int MAXN = 300;
int a[MAXN], b[MAXN], pre[MAXN];
deque<int> q;
void solve() {
	int n, m; cin >> n >> m;
	F (i, 1, n) cin >> a[i];
	F (i, 1, m) cin >> b[i];
	int sum_a = 0, sum_b = 0;
	F (i, 1, n) sum_a ^= a[i];
	F (i, 1, n) {
		pre[i] = pre[i - 1] ^ a[i];
	}
	F (i, 1, m) sum_b ^= b[i];
	// F (i, 1, n) {
	// 	cerr << bitset<4>(a[i]) << " \n"[i == n];
	// }
	// F (i, 1, m) {
	// 	cerr << bitset<4>(b[i]) << " \n"[i == m];
	// }
	if (sum_a != sum_b) {
		cout << "No\n"; return;
	}
	int T = n - m;
	if (m == 1) {
		#ifdef LOCAL
			cerr << "m = 1\n";
		#endif
		cout << "Yes\n";
		F (i, 1, T) cout << "1 ";
		cout << "\n";
		return;
	}
	if (T <= 16) {
		#ifdef LOCAL
			cerr << "bf\n";
		#endif
		fir (s, 0, 1 << T) {
			if ([&] {
				q.clear();
				F (i, 1, n) q.emplace_back(a[i]);
				fir (j, 0, T) {
					if (s >> j & 1) { // op 2
						int x = q.back(); q.pop_back();
						int y = q.back(); q.pop_back();
						q.push_front(x ^ y);
					} else {
						int x = q.front(); q.pop_front();
						int y = q.front(); q.pop_front();
						q.push_back(x ^ y);
					}
				}
				F (i, 1, m) {
					if (q[i - 1] != b[i]) return false;
				}
				return true;
			}()) {
				cout << "Yes\n";
				fir (j, 0, T) {
					cout << (s >> j & 1) + 1 << " ";
				} cout << "\n";
				return;
			}
		}
		cout << "No\n";
		return;
	}
	cout << "Yes\n";
	F (i, 1, T) {
		cout << "1 ";
	} cout << "\n";
	// auto ll = [&] {
	// 	cout << "1 ";
	// };
	// auto rr = [&] {
	// 	cout << "2 ";
	// };
	// if (7 <= test_id && test_id <= 11) {
	// 	static bool dp[280][280], where[280][280];
	// 	F (i, 0, n) F (j, 0, m) dp[i][j] = where[i][j] = 0;
	// 	dp[3][3] = true;
	// 	F (i, 4, n) {
	// 		F (j, 4, m) {
	// 			if (!dp[i][j])
	// 			F (p, 4, i) {
	// 				if ((pre[i] ^ pre[p - 1]) == b[j]) {
	// 					dp[i][j] |= dp[p - 1][j - 1];
	// 					where[i][j] = p - 1;
	// 				}
	// 			}
	// 		}
	// 	}
	// 	if (!dp[n][m]) {
	// 		cout << "No\n"; return;
	// 	}
	// 	auto print = [&](auto&& print, int p, int cur) {
	// 		if (p <= 3) {
	// 			cerr << cur << "\n";
	// 			assert(cur == 3);
	// 			assert(p == 3);
	// 			return;
	// 		}
	// 		print(print, where[p][cur], cur - 1);
	// 		cout << p << " ";
	// 	}; print(print, n, m); cout << "\n";
	// 	cout << "Yes\n??\n";
	// // 	F (i, 1, m - 1) {
	// // 		if (a[i] != b[i]) {
	// // 			cout << "No\n"; return;
	// // 		}
	// // 	}
	// // 	int s = 0;
	// // 	F (i, m, n) {
	// // 		s ^= a[i];
	// // 	}
	// // 	if (s != b[m]) {
	// // 		cout << "No\n"; return;
	// // 	}
	// // #ifdef LOCAL
	// // 	cerr << "task B\n";
	// // #endif
	// // 	if (T == 0) {
	// // 		cout << "Yes\n\n"; return;
	// // 	}
	// // 	int L = T / 3, R = L * 2;
	// // 	if (T % 3 == 0) {
	// // 		cout << "Yes\n";
	// // 		F (i, 1, L) {
	// // 			rr();
	// // 			rr();
	// // 			ll();
	// // 		} cout << "\n"; return;
	// // 	} else {
	// // 		cout << "No\n"; return;
	// // 	}
	// }
	// if (m == 2) {
	// 	#ifdef LOCAL
	// 		cerr << "m = 2\n";
	// 	#endif
	// 	F (i, 1, n) {
	// 		if (a[i] == b[1] || a[i] == b[2]) {
	// 			cout << "Yes\n";
	// 			if (a[i] == b[1]) {
	// 				int L = i - 1, R = n - i;
	// 				while (R >= 2) {
	// 					R -= 2;
	// 					L += 1;
	// 					rr();
	// 				}

	// 			} else {

	// 			}
	// 			return;
	// 		}
	// 	}
	// 	cout << "No\n";
	// }
}
int main() {
	freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int T; cin >> test_id >> T;
	while (T--) {
		solve();
	}
	return 0;
}