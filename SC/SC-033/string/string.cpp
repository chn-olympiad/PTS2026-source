#include <bits/stdc++.h>
#define fup(i, l, r) for (int i = (l); i <= (r); i++)
#define fdw(i, l, r) for (int i = (l); i >= (r); i--)
using lld = long long;
const int N = 205;
int C, T, n, K;
char S[N];
int calc(std::string tt, std::string ss) {
	int l = tt.length();
	int cnt = 0;
	fup(i, 0, l - 1) fup(j, 1, l - i) {
		// if (tt.substr(i, j) < ss) {
		// 	std::cout << "[" << i << ", " << j << "] " << tt.substr(i, j) << "\n";
		// }
		cnt += tt.substr(i, j) < ss;
	}
	return cnt;
}
void solve1() {
	std::string ss;
	fup(i, 1, n) ss += S[i];
	fup(l, n, 15) {
		fup(s, 0, (1 << l) - 1) {
			std::string tt;
			fup(i, 0, l - 1) tt += (s >> i & 1) + '0';
			bool f = false;
			fup(i, 0, l - 1) if (ss == tt.substr(i, n)) { f = true; break; }
			if (f) {
				if (calc(tt, ss) == K) {
					std::cout << tt << '\n';
					return;
				}
			}
		}
	}
	puts("Impossible");
}


int F[55][2005];
struct State {
	int k, s, o;
} prv[55][2005];
void cmn(int& x, int y) { x = std::min(x, y); }
void upd(int k, int s, int _k, int _s, int op) {
	if (F[_k][_s] + 1 < F[k][s]) {
		F[k][s] = F[_k][_s] + 1;
		prv[k][s] = { _k, _s, op };
	}
}
std::string find(int k, int s) {
	if (!s) {
		std::string ret;
		fup(i, 1, n) ret += S[i];
		return ret;
	}
	State st = prv[k][s];
	std::string ret = find(st.k, st.s);
	// if (st.o == 0) return '0' + ret;
	// if (st.o == 1) return '1' + ret;
	if (st.o == 2) return ret + '0';
	return ret + '1';
}
void solve() {
	scanf("%d%d %s", &n, &K, S + 1);
	if (C <= 3) {
		solve1();
	} else {
		K -= (n + 2) * (n - 1) / 2;
		// printf("K = %d\n", K);
		if (K < 0) return puts("Impossible"), void();
		fup(k, 0, n) F[k][0] = 1e9;
		F[n][0] = n;
		fup(s, 1, K) fup(k, 0, n) {
			F[k][s] = 1e9;
			if (k && s - std::min(k, n - 1) >= 0) {
				upd(k, s, k - 1, s - std::min(k, n - 1), 2);
			}
			if (k == n && s - std::min(k, n - 1) >= 0) {
				upd(k, s, k, s - std::min(k, n - 1), 2);
			}
			if (k) {
				upd(k, s, 0, s, 3);
			}
			// if (F[k][s] < 1e9) printf("! %d %d : %d\n", k, s, F[k][s]);
		}
		int ans = 1e9, _k;
		fup(k, 0, n) {
			if (F[k][K] < ans) {
				ans = F[k][K];
				_k = k;
			}
		}
		if (ans >= 1e9) puts("Impossible");
		else {
			printf("%d\n", ans);
			// printf("! %d\n", _k);
			std::string sans = find(_k, K);
			// std::string ss;
			// fup(i, 1, n) ss += S[i];
			// assert(calc(sans, ss) == K);
			std::cout << sans << "\n";
		}
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &C, &T);
	// std::string tt = "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010";
	// std::string ss = "0000000";
	// printf("%d\n", calc(tt, ss));
	while (T--) solve();
	fclose(stdin), fclose(stdout);
	return 0;
}