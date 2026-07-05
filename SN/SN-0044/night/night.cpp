#include <bits/stdc++.h>
#define il inline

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
int n, m, a[N], b[N];

namespace S1 {
	int q[N];
	il void main() {
		int c = n - m;
		for(int S = 0; S < (1 << c); S++) {
			int l = n, r = 2 * n - 1;
			for(int i = 1; i <= n; i++) q[l + i - 1] = a[i];
			for(int i = 1; i <= c; i++) {
				if(!((S >> i - 1) & 1)) {
					int x = q[l], y = q[l + 1];
					q[l] = q[l + 1] = 0; l += 2;
					q[++r] = x ^ y;
				}
				else {
					int x = q[r], y = q[r - 1];
					q[r] = q[r - 1] = 0; r -= 2;
					q[--l] = x ^ y;
				}
			}
			int flg = 1;
			for(int i = l; i <= r; i++) if(q[i] != b[i - l + 1]) flg = 0;
			if(flg) {
				fout << "Yes\n";
				for(int i = 1; i <= c; i++) fout << ((S >> i - 1) & 1) + 1 << ' ';
				fout << '\n';
				return ;
			}
		}
		fout << "No\n";
	}
}

namespace S2 {
	il void main() {
		int sum = 0;
		for(int i = 1; i <= n; i++) sum ^= a[i];
		if(sum == b[1]) {
			fout << "Yes\n";
			for(int i = 1; i < n; i++) fout << "1 "; fout << '\n';
		}
		else {
			fout << "No\n";
		}
	}
}

il void solve() {
	fin >> n >> m;
	for(int i = 1; i <= n; i++) fin >> a[i];
	for(int i = 1; i <= m; i++) fin >> b[i];
	if(1 <= C && C <= 2) S1::main();
	if(C == 3) S2::main();
}

il void main() {
	fin >> C >> T;
	while(T--) solve();
}
}
il void File() {freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);}
bool End;
il void Usd() {cerr << (&Beg - &End) / 1024.0 / 1024.0 << "MB " << (double)clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";}
int main() {
	File();
	My_Space::main();
	Usd();
	return 0;
}
