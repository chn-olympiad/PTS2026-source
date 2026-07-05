#include <bits/stdc++.h>
using namespace std;
char *p1, *p2, buf[1 << 20];
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), p1 == p2) ? EOF : *p1 ++)
template <typename T> inline void read(T &u) {
	u = 0; bool fl = 0; char c = gc();
	while (!isdigit(c)) fl |= c == '-', c = gc();
	while (isdigit(c)) u = (u << 3) + (u << 1) + (c ^ 48), c = gc();
	if (fl) u = ~(u - 1);
}
#define lowbit(i) (i & (-i))
#define eb emplace_back
typedef unsigned long long ull;
typedef long long ll;
const int N = 255;
int n, m, tid, a[N], b[N], c[N], s[N];
int stk[N], top;
inline bool generate(int op, int l, int r) {
	int dam = r - l + 1;
	l = l - 1, r = n - r, top = 0;
	// cerr << l + r + dam << '\n';
	while (max(l, r) > 1) {
		if (l > r) l -= 2, r += 1, stk[++ top] = 1;
		else l += 1, r -= 2, stk[++ top] = 2;
	}
	if (l == r) return 0;
	// cerr << l << ' ' << r << '\n';
	int L = 0, R = 0;
	if (l == 1) R = dam; else L = dam;
	while (max(L, R) > 1) {
		if (L > R) L -= 2, R += 1, stk[++ top] = 1;
		else L += 1, R -= 2, stk[++ top] = 2;
	}
	if (L == R) return 0;
	if ((L == 1 && op == 1) || (R == 1 && op == 2)) {
		// cerr << l << ' ' << r << '\n';
		// cerr << L << ' ' << R << '\n';
		cout << "Yes\n";
		// assert(top == n - m);
		for (int i = 1; i <= top; ++ i) cout << stk[i] << (top == i ? '\n' : ' ');
		return 1;
	} return 0;
}
int XD;
inline void solve() {
	// cout << '\n';
	// cout << "Case: " << ++ XD << '\n';
	read(n), read(m);
	int sum = 0;
	for (int i = 1; i <= n; ++ i) read(a[i]), s[i] = s[i - 1] ^ a[i];
	for (int i = 1; i <= m; ++ i) read(b[i]), sum ^= b[i];
	if (sum != s[n]) { cout << "No\n"; return ;}
	if (m == 1) {
		cout << "Yes\n";
		for (int i = 1; i <= n; ++ i) cout << '1' << (n == i ? '\n' : ' ');
		return ;
	} if (m == 2) {
		for (int l = 1; l <= n; ++ l)
			for (int r = l; r <= n; ++ r) {
				if ((s[r] ^ s[l - 1]) == b[1] && generate(1, l, r)) return ;
				if ((s[r] ^ s[l - 1]) == b[2] && generate(2, l, r)) return ;
			}
		cout << "No\n";
		return ;
	} if (n - m <= 16) {
		int tim = n - m;
		for (int S = 0; S < (1 << tim); ++ S) {
			for (int i = 1; i <= n; ++ i) c[i] = a[i];
			int nw = n;
			for (int i = 0; i < tim; ++ i) if ((S >> i) & 1) {
				int v = c[nw] ^ c[nw - 1]; -- nw;
				for (int i = nw; i >= 2; -- i) c[i] = c[i - 1];
				c[1] = v;
			} else {
				int v = c[1] ^ c[2]; -- nw;
				for (int i = 1; i < nw; ++ i) c[i] = c[i + 2];
				c[nw] = v;
			}
			bool fl = 1;
			for (int i = 1; i <= m; ++ i) if (!(fl &= (b[i] == c[i]))) break;
			if (fl) {
				cout << "Yes\n";
				for (int i = 0; i < tim; ++ i) {
					cout << ((S >> i) & 1) + 1;
					if (i + 1 < tim) cout << ' ';
				} cout << '\n'; return ;
			}
		}
		cout << "No\n";
		return ;
	}
	cout << "No\n";
	/*
		NOOOOOOO!!!
		XoX
	*/
}
signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int T; read(tid), read(T); while (T --) solve();
}