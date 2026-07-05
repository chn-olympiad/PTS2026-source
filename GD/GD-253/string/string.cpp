#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
#define mems(x, v) memset((x), (v), sizeof (x))
#define mcpy(x, y) memcpy((x), (y), sizeof (x))
using namespace std;
typedef pair <int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
typedef long double wisdom;

namespace A {
	int n, k, a[205], b[205];
	bool check(int x) {
		for (int i = 1, j = x; i <= n; i++, j++) if (a[i] != b[j]) return false;
		return true;
	}
	bool cmp(int l, int r) {
		for (int i = 1, j = l; i <= n && j <= r; i++, j++) if (a[i] != b[j]) return b[j] < a[i];
		return r - l + 1 < n;
	}
	void solve() {
		scanf("%d%d", &n, &k);
		for (int i = 1; i <= n; i++) scanf("%1d", &a[i]);
		for (int len = n; len <= 15; len++) {
			for (int S = 0; S < (1 << len); S++) {
				for (int i = 1; i <= len; i++) b[i] = (S >> (i - 1) & 1);
				bool FL = false; for (int i = 1; i + n - 1 <= len; i++) if (check(i)) {FL = true; break;}
				if (!FL) continue; int tot = 0;
				for (int l = 1; l <= len; l++) for (int r = l; r <= len; r++) tot += cmp(l, r);
				if (tot == k) {
					for (int i = 1; i <= len; i++) printf("%d", b[i]); puts("");
					return;
				}
			}
		}
		puts("Impossible");
	}
}
namespace B {
	bool h1r0(int id) {return 4 <= id && id <= 6;}
	int n, k, a[205], b[114514], F[114514];
	inline int rcal(int x) {
		int t = 0;
		for (int i = 1; i <= x; i++) t += min(x - i + 1, n - 1);
		return t;
	}
	inline int cal(int x) {return F[x];}
	void solve() {
		scanf("%d%d", &n, &k);
		for (int i = 1; i <= n; i++) scanf("%1d", &a[i]);
		if (k < n * (n + 1) / 2 - 1) {puts("Impossible"); return;}
		for (int i = 1; i < n; i++) F[i] = rcal(i);
		for (int len = n;; len++) {
			F[len] = rcal(len);
			for (int i = 1; i <= len; i++) b[i] = 0;
			if (cal(len) == k) {for (int t = 1; t <= len; t++) printf("%d", b[t]); puts(""); return;}
			for (int i = 1; i <= len; i++) {
				b[i] = 1;
				if ((i - 1 >= n || len - i >= n) && cal(i - 1) + cal(len - i) == k) {for (int t = 1; t <= len; t++) printf("%d", b[t]); puts(""); return;}
				b[i] = 0;
			}
			for (int i = 1; i <= len; i++) for (int j = i + 1; j <= len; j++) {
				b[i] = b[j] = 1;
				if ((i - 1 >= n || j - i - 1 >= n || len - j >= n) && cal(i - 1) + cal(j - i - 1) + cal(len - j) == k) {for (int t = 1; t <= len; t++) printf("%d", b[t]); puts(""); return;}
				b[i] = b[j] = 0;
			}
		}
	}
}
int main() {
	freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
	int id, T; scanf("%d%d", &id, &T);
	while (T--) B::h1r0(id) ? B::solve() : A::solve();
	return 0;
}
