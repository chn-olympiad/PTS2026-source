#include<bits/stdc++.h>
using namespace std;

namespace MyNamespace {
typedef long long ll;
typedef unsigned int uint;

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

constexpr int fn = 250;
constexpr int N = fn + 10;

int tp;

int n, m; uint a[N], b[N];

namespace Sub1 {
	int ans[N], ans_l;
	uint c[N]; int l, r;
	bool found_ans;
	void enm() {
		if (r - l + 1 == m) {
			if (equal(c + l, c + r + 1, b + 1)) {
				found_ans = 1;
				printf("Yes\n");
				for (int i = 1; i <= ans_l; ++i) wrsp(ans[i]);
				wrln();
			}
			return;
		}

		{
			ll p = c[r], q = c[r - 1];
			c[--l] = c[r] ^ c[r - 1], r -= 2;
			ans[++ans_l] = 2;
			enm();
			--ans_l;
			++l, r += 2;
			c[r] = p, c[r - 1] = q;
			if (found_ans) return;
		}

		{
			ll p = c[l], q = c[l + 1];
			c[++r] = c[l] ^ c[l + 1], l += 2;
			ans[++ans_l] = 1;
			enm();
			--ans_l;
			--r, l -= 2;
			c[l] = p, c[l + 1] = q;
			if (found_ans) return;
		}
		return;
	}
	void doit() {
		ans_l = 0, found_ans = 0;
		l = n + 1, r = n * 2, copy(a + 1, a + n + 1, c + l);
		enm();
		if (!found_ans) printf("No\n");
		return;
	}
} // namespace Sub1

namespace Sub2 {
	void doit() {
		uint xum = 0;
		for (int i = 1; i <= n; ++i) xum ^= a[i];
		if (xum != b[1]) printf("No\n");
		else {
			printf("Yes\n");
			for (int i = 1; i < n; ++i) wrsp(1);
			wrln();
		}
		return;
	}
} // namespace Sub2

void solve_tc() {
	n = rd(), m = rd();
	for (int i = 1; i <= n; ++i) a[i] = rd();
	for (int i = 1; i <= m; ++i) b[i] = rd();

	if (n <= 16) Sub1::doit();
	else Sub2::doit();
	return;
}
void NamespaceMain() {
	tp = rd();
	int T = rd();
	while (T--) solve_tc();
	return;
}
}
int main() {
	ignore = freopen("night.in", "r", stdin);
	ignore = freopen("night.out", "w", stdout);
	MyNamespace::NamespaceMain();
	return 0;
}