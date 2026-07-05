#include<bits/stdc++.h>
using namespace std;

namespace MyNamespace {
typedef long long ll;

namespace {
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

namespace {
	#define bug(x) << #x << '=' << (x) << ' '
	#define siz(A) int((A).size())

	template<typename T>
	constexpr inline T& Max(T &x, const T &y) { return x = max(x, y); }
	template<typename T>
	constexpr inline T& Min(T &x, const T &y) { return x = min(x, y); }

	mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
	inline ll get_rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rnd); }
	inline ll get_rnd_w(ll l, ll r, ll t) {
		ll res = get_rnd(l, r);
		while (t > 0) Max(res, get_rnd(l, r)), --t;
		while (t < 0) Min(res, get_rnd(l, r)), ++t;
		return res;
	}
}

constexpr int fn = 2e6;
constexpr int N = fn + 10;

int tp, T;

int n, prm[N];
void gen_tc() {
	// n = get_rnd(1, 10);
	n = get_rnd(1, 100);
	// n = get_rnd(1, 1000);
	// n = 3e4;
	wrln(n);

	iota(prm, prm + n, 0);
	shuffle(prm, prm + n, rnd);
	for (int i = 0; i < n; ++i) wrsp(prm[i]);
	wrln();

	return;
}
void NamespaceMain() {
	tp = 0, T = 10;
	wrln(tp, T);
	while (T--) gen_tc();
	return;
}
}
int main() {
	ignore = freopen("perm.in", "w", stdout);
	MyNamespace::NamespaceMain();
	return 0;
}