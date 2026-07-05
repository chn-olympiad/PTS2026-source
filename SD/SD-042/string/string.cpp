#include <bits/stdc++.h>

#define debug(...) fprintf(stderr, __VA_ARGS__)

template <typename type>
inline void read(type &x) {
	x = 0; bool flag = false; char ch = getchar();
	while (!isdigit(ch)) flag = ch == '-', ch = getchar();
	while (isdigit(ch)) x = (x << 1) + (x << 3) + (ch & 15), ch = getchar();
	flag ? x = -x : 0;
}
template <typename type>
inline void write(type x, bool mode = 1) {
	x < 0 ? putchar('-'), x = -x : 0; static int stack[35], top(0);
	do stack[++top] = x % 10, x /= 10; while (x);
	while (top) putchar(stack[top--] | 48);
	mode ? putchar('\n') : putchar(' ');
}

using namespace std;

constexpr int MaxN = 205;

int n, k;
string s, t;

void solve() {
	cin >> n >> k >> s;
	
	for (int len = n; len <= 15; len++) {
		for (int S = 0; S < (1 << len); S++) {
			t.clear();
			for (int i = 0; i < len; i++)
				t += to_string((int)((S >> i) & 1));
			bool ok = false;
			for (int i = 0; i <= len - n; i++) {
				ok |= t.substr(i, n) == s;
			} 
			if (!ok) continue;
//			cerr << t << " = \n";
			int res = 0;
			for (int l = 0; l < len; l++) {
				int det = res;
				for (int r = l; r < len; r++) {
					if (t[r] > s[r - l]) break;
					if (t[r] < s[r - l]) {
//						debug(" l = %d, r = %d, res += %d\n", l, r, len - r);
						res += len - r;
						break;
					}
					if (r - l + 1 == n) break;
					++ res;
				}
				det = res - det;
//				debug(" l = %d, det = %d\n", l, det);
			}
//			cerr << res << '\n';
			if (res == k) {
				cout << t << '\n';
				return;
			}
		}
	}
	
	cout << "Impossible\n";
}

signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int cid, T;
	cin >> cid >> T;
	while (T--) solve();
}
