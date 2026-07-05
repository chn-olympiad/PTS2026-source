#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define repr(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define perr(i, a, b) for (int i = (a); i > (b); --i)
template <class T1, class T2> inline void ckmx(T1 &a, T2 b) { (a < b) && (a = b); }
template <class T1, class T2> inline void ckmn(T1 &a, T2 b) { (a > b) && (a = b); }
typedef long long ll;
typedef unsigned int us;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef vector <int> vi;
#define fi first
#define se second

int n, m, a[255], b[255];
int c[100];
vi ans;
int ok;

template <class T> inline void rd(T &a, int c = 0) {
	while (!isdigit(c = getchar()));
	for (a = 0; isdigit(c); c = getchar()) a = (a << 3) + (a << 1) + (c ^ 48);
}
template <class T> void wrt(T x) {
	if (x > 9) wrt(x / 10);
	putchar(x % 10 ^ 48);
}
void dfs(int f, int l, int r) {
	if (f > n - m) {
		if (ok) return;
		int flg = 1;
		rep(i, 1, m) flg &= b[i] == c[i + l - 1];
		if (flg) {
//			rep(i, l, r) cout << c[i] << "   "; cout << endl;
			ok = 1;
			puts("Yes");
			for (auto x : ans) cout << x << " "; cout << endl;
		}
		return;
	}
	ans.push_back(1);
	int x = c[r + 1];
	c[r + 1] = c[l] ^ c[l + 1];
	dfs(f + 1, l + 2, r + 1);
	c[r + 1] = x;
	ans[ans.size() - 1] = 2;
	x = c[l - 1];
	c[l - 1] = c[r] ^ c[r - 1];
	dfs(f + 1, l - 1, r - 2);
	ans.pop_back();
	c[l - 1] = x;
}
void sol1() {
	ok = 0, ans.clear();
	rep(i, 1, n) c[i + 30] = a[i];
	dfs(1, 31, 30 + n);
	if (!ok) puts("No");
}
void sol2() {
	int xr = 0;
	rep(i, 1, n) xr ^= a[i];
	if (xr == b[1]) {
		puts("Yes");
		repr(i, 1, n) cout << "1 "; cout << endl;
	} else puts("No");
}
void solve(int cs) {
	rd(n), rd(m);
	rep(i, 1, n) rd(a[i]);
	rep(i, 1, m) rd(b[i]); 
	if (cs <= 2) return sol1();
	else if (m == 1) return sol2();
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	rd(c), rd(t);
	while (t--) solve(c);
}

