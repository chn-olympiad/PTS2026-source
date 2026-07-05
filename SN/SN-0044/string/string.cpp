#include <bits/stdc++.h>
#define il inline
#define pii array<int, 2>

using namespace std;
const int N = 2e5 + 5;
const int Inf = 2e9;
template <typename T> il void chkmin(T &x, T y) {x = min(x, y);}
template <typename T> il void chkmax(T &x, T y) {x = max(x, y);}
bool Beg;
namespace My_Space {
struct IO {
	static const int Size = (1 << 21);
	char buf[Size], *p1, *p2; int st[105], Top;
	~IO() {clear();}
	il void clear() {fwrite(buf, 1, Top, stdout); Top = 0;}
	il char gc() {return p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, Size, stdin), p1 == p2) ? EOF : *p1++;}
	il void pc(char c) {(Top == Size) && (clear(), 0); buf[Top++] = c;}
	il IO &operator >> (char &c) {while(c = gc(), isspace(c)); return *this;}
	template <typename T> il IO &operator >> (T &x) {
		x = 0; bool f = 0; char c = gc();
		while(!isdigit(c)) {if(c == '-') f = 1; c = gc();}
		while(isdigit(c)) x = (x << 1) + (x << 3) + (c ^ 48), c = gc();
		f ? x = -x : 0;
		return *this;
	}
	il IO &operator >> (string &s) {
		s = ""; char c = gc();
		while(isspace(c)) c = gc();
		while(!isspace(c) && c != EOF) s += c, c = gc();
		return *this;
	}
	il IO &operator << (const char c) {pc(c); return *this;}
	template <typename T> il IO &operator << (T x) {
		if(x < 0) pc('-'), x = -x;
		do st[++st[0]] = x % 10, x /= 10; while(x);
		while(st[0]) pc('0' + st[st[0]--]);
		return *this;
	}
	il IO &operator << (const char *s) {for(int i = 0; s[i]; i++) pc(s[i]); return *this;}
}fin, fout;

int C, T;
int n, k; string s;

namespace S1 {
	int c[20];
	il int check(int n) {
		int res = 0;
		for(int i = 1; i <= n; i++) {
			int flg = 0, pos = 0;
			for(int j = i; j <= n; j++) {
				if(pos < s.size()) {
					if(c[j] < s[pos] - '0') flg = 1;
					else if(c[j] > s[pos] - '0') break;
					pos++;
				}
				if(flg == 1) {res += n - j + 1; break;}
				if(flg == 0 && j - i + 1 < s.size()) res++;
			}
		}
		int flg = 0;
		for(int i = 1; i + s.size() - 1 <= n; i++) {
			int flag = 1, j = i + s.size() - 1;
			for(int k = i; k <= j; k++) {
				if(c[k] != s[k - i] - '0') flag = 0;
			}
			flg |= flag;
		}
		if(flg && res == k) return 1;
		return 0;
	}
	il void main() {
		for(int i = n; i <= 15; i++) {
			for(int S = 0; S <= (1 << i); S++) {
				for(int j = 1; j <= i; j++) c[j] = (S >> j - 1) & 1;
				if(check(i)) {
					for(int j = 1; j <= i; j++) fout << c[j]; fout << '\n';
					return ;
				}
			}
		}
		fout << "Impossible\n";
	}
}

namespace S2 {
	int f[2005][2]; pii pre[2005][2];
	int w[2005];
	int res[N], len;
	il int S(int l, int r) {return (l + r) * (r - l + 1) / 2;}
	il void main() {
		for(int i = 0; i <= k; i++) f[i][0] = f[i][1] = Inf;
		f[0][0] = 0;
		for(int i = 1; i <= k; i++) w[i] = S(max(i - n + 2, 1), i);
		for(int i = 0; i <= k; i++) {
			for(int c = 0; c < 2; c++) {
				if(f[i][c] == Inf) continue;
				for(int j = 1; j <= k; j++) {
					if(i + w[j] > k) break;
					int p = i + w[j], q = c | (j >= n);
					if(f[i][c] + j + 1 < f[p][q]) {
						f[p][q] = f[i][c] + j + 1;
						pre[p][q] = {i, c};
					}
				}
			}
		}
		if(f[k][1] == Inf) {fout << "Impossible\n"; return ;}
		int x = k, y = 1; len = 0;
		while(1) {
			int nx = pre[x][y][0], ny = pre[x][y][1];
			int t = f[x][y] - f[nx][ny];
			for(int i = 1; i < t; i++) res[++len] = 0; res[++len] = 1;
			x = nx, y = ny;
			if(x == 0 && y == 0) break;
		}
		for(int i = 1; i < len; i++) fout << res[i]; fout << '\n';
	}
}

namespace S3 {
	bool f[205][2005][55][2][2];
	array <int, 4> pre[205][2005][55][2][2];
	il void main() {
		memset(f, 0, sizeof f);
		f[0][0][0][0][0] = f[0][0][0][0][1] = 1;
		for(int i = 1; i <= min(k, 200); i++) {
			for(int j = 0; j <= k; j++) {
				for(int c = 0; c <= n; c++) {
					for(int p = 0; p < 2; p++) {
						for(int q = 0; q < 2; q++) {
							if(f[i - 1][j][c][p][q] == 0) continue;
							//0
							int ni = i, nj = j + i, nc = min(n, q == 0 ? c + 1 : 1), np = p, nq = 0;
							if(nj <= k) {
								f[ni][nj][nc][np][nq] = 1;
								pre[ni][nj][nc][np][nq] = {j, c, p, q};
							}
							//1
							ni = i, nc = min(n, q == 1 ? c + 1 : 1), np = p | (nc == n), nq = 1; 
							if(nc < n) nj = j + i;
							else nj = j + n - 1;
							if(nj <= k) {
								f[ni][nj][nc][np][nq] = 1;
								pre[ni][nj][nc][np][nq] = {j, c, p, q};
							}
						}
					}
				}
			}
		}
		int x0 = 0, x1 = 0, x2 = 0, x3 = 0, x4 = 0;
		for(int i = 1; i <= min(k, 200); i++) {
			for(int c = 0; c <= n; c++) {
				for(int q = 0; q < 2; q++) {
					if(f[i][k][c][1][q]) {
						x0 = i, x1 = k, x2 = c, x3 = 1, x4 = q;
						break;
					}
				}
				if(x1) break;
			}
			if(x1) break;
		}
		if(!x1) {fout << "Impossible\n"; return ;}
		while(1) {
			fout << x4;
			array <int, 4> nxt = pre[x0][x1][x2][x3][x4];
			x0--, x1 = nxt[0], x2 = nxt[1], x3 = nxt[2], x4 = nxt[3];
			if(!x0) break;
		}
		fout << '\n';
	}
}

il void solve() {
	fin >> n >> k >> s;
	if(1 <= C && C <= 3) S1::main();
	if(4 <= C && C <= 6) S2::main();
	if(7 <= C && C <= 9) S3::main();
}

il void main() {
	fin >> C >> T;
	while(T--) solve();
}
}
il void File() {freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);}
bool End;
il void Usd() {cerr << (&Beg - &End) / 1024.0 / 1024.0 << "MB " << (double)clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";}
int main() {
	File();
	My_Space::main();
	Usd();
	return 0;
}

