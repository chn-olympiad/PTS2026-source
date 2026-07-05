// Go in my style.
// Not afraid to dark.

#include <bits/stdc++.h>
using namespace std;

#define inline __inline__ __attribute__ ((always_inline))

namespace io {
	int pos;
	inline int read(int &p = pos) {
		static int v; static char c;
		p = 0, v = 1, c = getchar();
		while (!isdigit(c)) {
			if (c == '-') v = -1;
			c = getchar();
		}
		while (isdigit(c)) {
			p = (p << 1) + (p << 3) + (c - 48);
			c = getchar();
		}
		return p = v == 1 ? p : -p;
	}
	inline void write(int x) {
		static int sta[65], top;
		top = 0;
		if (x < 0) putchar('-'), x = -x;
		do {
			sta[++top] = x % 10;
			x /= 10;
		} while (x);
		while (top) putchar(sta[top--] + 48);
	}
}

const int N = 250;
int n, m, a[N + 5], b[N + 5];

namespace sol1 {
	int tmpa[N * 3 + 5];
	inline void sol() {
		int d = n - m;
		if (d == 0) {
			puts("Yes\n");
			return ;
		}
		for (int s = 0; s < (1 << d); ++s) {
			int l = n + 1, r = n * 2;
			for (int i = 1; i <= n; ++i) tmpa[i + n] = a[i];
			for (int i = 0; i < d; ++i)
				if (s >> i & 1) {
					--l;
					tmpa[l] = tmpa[r] ^ tmpa[r - 1];
					r -= 2;
				} else {
					++r;
					tmpa[r] = tmpa[l] ^ tmpa[l + 1];
					l += 2;
				}
			bool flg = true;
			for (int i = l; i <= r; ++i)
				if (b[i - l + 1] != tmpa[i])
					flg = false;
			if (flg) {
				puts("Yes");
				for (int i = 0; i < d; ++i)
					putchar('1' + (s >> i & 1)), putchar(" \n"[i == d - 1]);
				return ;
			}
		}
		puts("No");
	}
}

namespace sol2 {
	int tmpa[N * 3 + 5], al, ar;
	inline void flu() {
		al = n + 1, ar = n * 2;
		for (int i = 1; i <= n; ++i) tmpa[i + n] = a[i];
	}
	inline void doL() {
		++ar;
		tmpa[ar] = tmpa[al] ^ tmpa[al + 1];
		al += 2;
	}
	inline void doR() {
		--al;
		tmpa[al] = tmpa[ar] ^ tmpa[ar - 1];
		ar -= 2;
	}
	int f[2][N + 5][N + 5][N + 5], op[2][N + 5][N + 5][N + 5];
	int prex[N + 5];
	inline void sol() {
		if (m == 1) {
			int xr = 0;
			for (int i = 1; i <= n; ++i) xr ^= a[i];
			if (xr == b[1]) {
				puts("Yes");
				for (int j = 1; j < n; ++j) io::write(1), putchar(" \n"[j == n - 1]);
			} else {
				puts("No");
			}
			return ;
		}
		for (int i = 1; i <= n; ++i)
			prex[i] = prex[i - 1] ^ a[i];
		if (prex[n] != (b[1] ^ b[2])) {
			puts("No");
			return ;
		}
		for (int o = 0; o < 2; ++o)
			for (int i = 0; i <= n; ++i)
				for (int j = 0; j <= n; ++j)
					for (int k = 0; k <= n; ++k)
						f[o][i][j][k] = 0;
		for (int o = 0; o < 2; ++o)
			for (int i = 1; i <= n; ++i) {
				if (o == 0) f[o][i][i][0] = 1;
				else f[o][i][0][i] = 1;
				for (int sum = 0; sum <= n; ++sum)
					for (int l = 0, r = sum - l; l <= n; ++l) {
						if (l > 1 && f[o][i][l - 2][r + 1]) f[o][i][l][r] = 1, op[o][i][l][r] = 1;
						if (r > 1 && f[o][i][l + 1][r - 2]) f[o][i][l][r] = 1, op[o][i][l][r] = 2;
					}
			}
		int fL = -1, fR = 0, fY = 0, fO = 0, fT = 0;
		for (int L = 0; L <= n; ++L)
			for (int R = 0; L + R < n; ++R) {
				int osd = prex[L] ^ prex[n] ^ prex[n - R];
				if (osd == b[1]) {
					int p = n - L - R;
					for (int y = 1; y <= n; ++y)
						if (p % 3 != 0 && p % 3 == y % 3 && f[0][y][L][R]) {
							fL = L, fR = R, fY = y, fO = 1, fT = 0;
						} else
						if (p % 3 != 0 && (p + y) % 3 == 0 && f[1][y][L][R]) {
							fL = L, fR = R, fY = y, fO = 1, fT = 1;
						}
				}
				if (osd == b[2]) {
					int p = n - L - R;
					for (int y = 1; y <= n; ++y)
						if (p % 3 != 0 && (p + y) % 3 == 0 && f[0][y][L][R]) {
							fL = L, fR = R, fY = y, fO = 2, fT = 0;
						} else
						if (p % 3 != 0 && p % 3 == y % 3 && f[1][y][L][R]) {
							fL = L, fR = R, fY = y, fO = 2, fT = 1;
						}
				}
			}
		if (fL == -1) puts("No");
		else {
			puts("Yes");
//			printf("%d L:%d R:%d p:%d Y:%d T:%d O:%d\n", n, fL, fR, n - fL - fR, fY, fT, fO);
			int L = fL, R = fR, o = fT;
			int tL = 0, tR = 0;
			if (o == 0) tL = fY; else tR = fY;
			
			while (L != tL || R != tR) {
				printf("%d ", op[o][fY][L][R]);
				if (op[o][fY][L][R] == 1) L += 2, ++R;
				else R -= 2, --L;
			}
//			puts("here");
//			printf("%d %d\n", prex[L], prex[n] ^ prex[L]);
//			printf("%d %d\n", b[1], b[2]);
			int p = n - L - R, q = fY;
			if (o == 0) swap(p, q);
			if (p % 3 == 1) {
				while (p > 1) {
					p -= 3;
					printf("1 1 2 ");
				}
			} else {
				while (p > 2) {
					p -= 3;
					printf("1 1 2 ");
				}
				printf("1 ");
			}
//			puts("here");
			if (p % 3 == 2) {
				if (q % 3 == 1) {
					while (q > 1) {
						q -= 3;
						printf("1 1 2 ");
					}
				} else {
					while (q > 2) {
						q -= 3;
						printf("1 1 2 ");
					}
					printf("1 ");
				}
				puts("");
			} else {
				if (q % 3 == 1) {
					while (q > 1) {
						q -= 3;
						printf("2 2 1 ");
					}
				} else {
					while (q > 2) {
						q -= 3;
						printf("2 2 1 ");
					}
					printf("2 ");
				}
				puts("");
			}
		}
	}
}

inline void ARKNIGHTS() {
	io::read(n), io::read(m);
	for (int i = 1; i <= n; ++i) io::read(a[i]);
	for (int i = 1; i <= m; ++i) io::read(b[i]);
	
	if (n <= 16) sol1::sol();
	else
	if (m <= 2) sol2::sol();
}

signed main() {
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	io::read();
	for (int T = io::read(); T--; ARKNIGHTS()) ;
	
	return 0;
}