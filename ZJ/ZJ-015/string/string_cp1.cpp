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

int n, m; schar str[N];

namespace {
	constexpr int fidx = 3000;
	constexpr int Idx = fidx + 10;
	struct Trie {
		int idx, tr[Idx][2];
		inline int new_nde() {
			int x = ++idx;
			tr[x][0] = tr[x][1] = 0;
			return x;
		}
		void init() {
			idx = 0, new_nde();
			return;
		}
		void ins(schar ch) {
			
		}
	} trie;
	void proc_automaton() {
		trie.init();
		for (int i = 1; i <= n; ++i) trie.ins(str[i]);
		return;
	}
}

void solve_tc() {
	n = rd(), m = rd();
	ignore = scanf("%s", str + 1);
	for (int i = 1; i <= n; ++i) str[i] -= '0';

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