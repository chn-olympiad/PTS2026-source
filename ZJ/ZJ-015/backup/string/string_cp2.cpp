#include<bits/stdc++.h>
using namespace std;

namespace MyNamespace {
typedef long long ll;
typedef signed char schar;

inline namespace MyIO {
	inline ll rd() {
		char ch = getchar();
		ll s = 0, w = 1;
		while (!isdigit(ch)) {
			if (ch == '-') w = -1;
			ch = getchar();
		}
		while (isdigit(ch)) {
			s = (s << 3) + (s << 1) + (ch ^ 48);
			ch = getchar();
		}
		return (s * w);
	}
	template<typename T>
	inline void wr(T x) {
		if (x < 0) x = -x, putchar('-');
		if (x > 9) wr(x / 10);
		putchar(x % 10 + 48);
		return;
	}
	inline void wrsp() {}
	template<typename T, typename... Args>
	inline void wrsp(T x, Args... args) { wr(x), putchar(' '), wrsp(args...); }
	inline void wrln() { putchar('\n'); }
	template<typename T>
	inline void wrln(T x) { wr(x), wrln(); }
	template<typename T, typename... Args>
	inline void wrln(T x, Args... args) { wrsp(x), wrln(args...); }
}

inline namespace Base {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())

	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }
}

constexpr int fn = 200, fm = 3000;
constexpr int N = fn + 10, M = fm + 10;

int tp;

int n, m; schar a[N], b[N];

namespace {
	constexpr int fidx = 3000;
	constexpr int Idx = fidx + 10;
	int pmt[N];
	int nxt[N][2], lt[N][2], gt[N][2];
	void proc_automaton() {
		pmt[0] = pmt[1] = 0;
		for (int i = 2, j = 0; i <= n; ++i) {
			while (j > 0 && a[i] != a[j + 1]) j = pmt[j];
			if (a[i] == a[j + 1]) ++j;
			pmt[i] = j;
		}

		a[n + 1] = -1;
		for (int i = 1; i <= n; ++i) {
			for (int ch = 0; ch <= 1; ++ch) {
				// copy(a + 1, a + i + 1, b + 1);
				// b[i + 1] = ch;

				// nxt[i][ch] = n + 1;
				// for (int j = 1; j <= i; ++j) {
				// 	if (equal(b + )) {
				// 		nxt[i][ch] = j;
				// 		break;
				// 	}
				// }

				if (ch == a[i + 1]) nxt[i][ch] = i + 1;
				else nxt[i][ch] = nxt[pmt[i]][ch];

				int j = i;
				while (j > 0) {
					if (a[j + 1] < ch) gt[i][ch] += j;
					else if (a[j + 1] > ch) lt[i][ch] += j;
					j = pmt[j];
				}
			}
		}
		return;
	}
}

void solve_tc() {
	n = rd(), m = rd();
	ignore = scanf("%s", a + 1);
	for (int i = 1; i <= n; ++i) a[i] -= '0';

	proc_automaton();

	for (int i = 1; i <= n; ++i) {

	}
	return;
}
void NamespaceMain() {
	int T = rd();
	while (T--) solve_tc();
	return;
}
}
int main() {
	MyNamespace::NamespaceMain();
	return 0;
}