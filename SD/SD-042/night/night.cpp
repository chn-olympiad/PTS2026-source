#include <bits/stdc++.h>

#define debug(...) fprintf(stderr, __VA_ARGS__)

template <typename type>
inline void read(type &x) {
	x = 0; bool flag = false; char ch = getchar();
	while (!isdigit(ch)) flag = ch == '-', ch = getchar();
	while (isdigit(ch)) x = (x << 1) + (x << 3) + (ch & 15), ch = getchar();
	flag ? x = -x : 0;
}
template <typename type>
inline void write(type x, bool mode = 1) {
	x < 0 ? putchar('-'), x = -x : 0; static int stack[35], top(0);
	do stack[++top] = x % 10, x /= 10; while (x);
	while (top) putchar(stack[top--] | 48);
	mode ? putchar('\n') : putchar(' ');
}

using namespace std;

constexpr int MaxN = 1e3 + 10;

int cid, T;

int n, m;
int a[MaxN], b[MaxN];
int c[MaxN << 2], l, r;	

bool f[MaxN][MaxN];	

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
	read(n), read(m);
	for (int i = 1; i <= n; i++)
		read(a[i]);
	for (int i = 1; i <= m; i++)
		read(b[i]);
	if (m == 1) {
		int res = 0;
		for (int i = 1; i <= n; i++)
			res ^= a[i];
		if (res == b[1]) {
			puts("Yes");
			for (int i = 1; i <= n - m; i++)
				write(1, 0);
			puts("");
		} else {
			puts("No");
		}
	} else if (n - m <= 16) {
		int k = n - m;
		for (int S = 0; S < (1 << k); S++) {
			l = n + 1, r = n + n;
			for (int i = l; i <= r; i++)
				c[i] = a[i - l + 1];
			for (int t = 0; t < k; t++) if ((S >> t) & 1) {
				r ++;
				c[r] = c[l] ^ c[l + 1];
				l += 2;
			} else {
				-- l;
				c[l] = c[r] ^ c[r - 1];
				r -= 2;
			}
//			for (int i = l; i <= r; i++)
//				cout << c[i] << ' ';
//			debug("\n");
			bool ok = true;
			for (int i = l; i <= r; i++)
				ok &= c[i] == b[i - l + 1];
			if (ok) {
				puts("Yes");
				for (int t = 0; t < k; t++)
					write(((S >> t) & 1) ? 1 : 2, 0);
				puts("");
				return;
			}
		}
		puts("No");
	}
//	 else if (7 <= cid && cid <= 11) {
//		memset(f, 0, sizeof f);
//		f[0][3] = true;
//		for (int i = 1; i <= m - 3; i++) {
////			debug(" b[%d] = %d\n", i, b[i + 3]);
//			for (int l = 4; l <= n; l++) if (f[i - 1][l - 1]) {
//				int res = a[l] ^ a[l + 1] ^ a[l + 2];
//				for (int r = l + 3; r <= n; r++) {
//					res ^= a[r];
//					if (res == b[i + 3]) {
////						debug(" check [%d, %d] = %d\n", l, r, i + 3);
//						f[i][r] |= f[i - 1][l - 1];
//					}
//				}
//			}
//		}
//		
//		if (f[m - 3][n] && ((n - m) & 1)) {
//			puts("Yes");
//			debug(" n = %d, m = %d\n", n, m);
//		} else {
//			puts("No");
//		}
//	} 
	else {
		
		static int opt[MaxN];
		
		auto do_it = [&]() {
//			debug(" do_it : ");
//			for (int i = 1; i <= n - m; i++)
//				debug("%d ", opt[i]);
//			debug("\n");
			int l = n + 1, r = n + n;
			for (int i = l; i <= r; i++)
				c[i] = a[i - l + 1];
			for (int t = 1; t <= n - m; t++) {
				if (opt[t] == 1) {
					++ r;
					c[r] = c[l] ^ c[l + 1];
					l += 2;
				} else {
					-- l;
					c[l] = c[r] ^ c[r - 1];
					r -= 2;
				}
			}
			bool ok = true;
//			debug(" l = %d, r = %d\n", l, r);
//			for (int i = l; i <= r; i++)
//				debug("%d ", c[i]);
//			debug("\n");
			for (int i = l; i <= r; i++)
				ok &= c[i] == b[i - l + 1];
//			debug(" ok = %d\n", (int)ok);
			return ok; 
		};
		
		int k = 15;
		for (int S = 0; S < (1 << k); S++) {
			for (int t = 0; t < k; t++)
				opt[t + 1] = (int)((S >> t) & 1) + 1;
			for (int i = k + 1; i <= n - m; i++)
				opt[i] = 1;
			if (do_it()) {
				puts("Yes");
				for (int i = 1; i <= n - m; i++)
					write(opt[i], 0);
				puts(""); 
				return;
			}
			for (int i = k + 1; i <= n - m; i++)
				opt[i] = 2;
			if (do_it()) {
				puts("Yes");
				for (int i = 1; i <= n - m; i++)
					write(opt[i], 0);
				puts("");
				return;
			}
			for (int t = 0; t < k; t++)
				opt[n - m - t] = (int)((S >> t) & 1) + 1;
			for (int i = 1; i <= n - m - k + 1; i++)
				opt[i] = 1;
			if (do_it()) {
				puts("Yes");
				for (int i = 1; i <= n - m; i++)
					write(opt[i], 0);
				puts("");
				return;
			}
			shuffle(opt + 1, opt + n - m + 1, rng);
			if (do_it()) {
				puts("Yes");
				for (int i = 1; i <= n - m; i++)
					write(opt[i], 0);
				puts("");
				return;	
			}
			for (int i = 1; i <= n - m - k + 1; i++)
				opt[i] = 2;
			if (do_it()) {
				puts("Yes");
				for (int i = 1; i <= n - m; i++)
					write(opt[i], 0);
				puts("");
				return;
			}
			shuffle(opt + 1, opt + n - m + 1, rng);
			if (do_it()) {
				puts("Yes");
				for (int i = 1; i <= n - m; i++)
					write(opt[i], 0);
				puts("");
				return;	
			}
		}
		puts("No");
	}
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	read(cid), read(T);
	while (T--) solve();
}
