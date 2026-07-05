#include <bits/stdc++.h>
using namespace std;
struct IO {
	IO() {
		freopen("string.in", "r", stdin);
		freopen("string.out", "w", stdout);
	}
	~IO() {
		fclose(stdin);
		fclose(stdout);
	}
};
IO io;
#define pb emplace_back
const int N = 210;
int Tid, T;
int n, m;
char s[N];
namespace BFB {
	int Cost(int m, int n) {
		n--;
		if (m > n) return (2 * m - n + 1) * n / 2;
		return m * (m + 1) / 2;
	}
	int f[2010], c[2010], pre[2010];
	int cC;
	void Main() {
		if (n == 1) {
			// assert(0);
			puts(m == 0 ? "0" : "Impossible");
			return;
		}
		int lim = n * (n - 1) / 2 - 1;
		if (lim > m) return puts("Impossible"), void();
		int pp = -1;
		cC = 0;
		for (int i = 1; Cost(i, n) <= m; i++) {
			c[i] = Cost(i, n), cC++;
			if (c[i] == m) {
				pp = i;
			}
		}
		if (pp > 0) {
			for (int i = 1; i <= pp; i++) putchar('0');
			puts("");
			return;
		}
		f[0] = 0;
		memset(f, 0x3f, sizeof (f)), memset(pre, 0, sizeof (pre));
		for (int i = 1; i <= cC; i++) f[c[i]] = i, pre[c[i]] = i;
		for (int i = 1; i <= m; i++)
			for (int j = 1; j <= cC && c[j] < i; j++) {
				int w = f[i - c[j]] + j + 1;
				if (w < f[i]) f[i] = w, pre[i] = j;
			}
		int ans = 1e9, p = 0;
		for (int i = n; i <= cC; i++) {
			int cost = Cost(i, n);
			int w = i + 1 + f[m - cost];
			if (w < ans) ans = w, p = i;
		}
		for (int i = 1; i <= p; i++) putchar('0');
		m -= Cost(p, n);
		// cerr << f[m] << "\n"; exit(0);
		int now = m;
		while (now) {
			int v = now - c[pre[now]];
			// cerr << f[now] << " " << now << " " << pre[now] << "\n";
			putchar('1');
			for (int i = 1; i <= pre[now]; i++) putchar('0');
			now = v;
		}
		putchar('\n');
	}
}
namespace BFA {
	int a[20], b[20];
	bool CheckEq(int l, int r) {
		assert(r - l + 1 == n);
		for (int i = l; i <= r; i++) if (a[i] != b[i - l + 1]) return 0;
		return 1;
	}
	bool Compare(int l, int r) {
		for (int i = l; i <= r && i - l + 1 <= n; i++) if (a[i] != b[i - l + 1]) return a[i] < b[i - l + 1];
		return r - l + 1 < n;
	}
	void Main() {
		for (int i = 1; i <= n; i++) b[i] = s[i] - '0';
		for (int len = n; len <= 15; len++) {
			for (int i = 0; i < 1 << len; i++) {
				for (int j = 0; j < len; j++)
					a[j + 1] = (i >> j & 1);
				int mark = 0;
				for (int i = 1; i + n - 1 <= len; i++) mark |= CheckEq(i, i + n - 1);
				if (!mark) continue;
				int cnt = 0;
				for (int i = 1; i <= len; i++) for (int j = i; j <= len; j++)
					cnt += Compare(i, j);
				// if (len == 4 && i == 10) {
				// 	cerr << "?? " << cnt << "\n";
				// }
				if (cnt == m) {
					for (int i = 1; i <= len; i++) printf("%d", a[i]);
					puts("");
					return;
				}
			}
		}
		puts("Impossible");
	}
}
namespace BFC {
	int Cost(int m, int n) {
		n--;
		if (m > n) return (2 * m - n + 1) * n / 2;
		return m * (m + 1) / 2;
	}
	int Cr(int a) { return a * (2 * n + a - 1) / 2; }
	int Cl(int b, int len) {
		return b * (len * 2 + b + 1) / 2;
	}
	struct Info {
		int a, b, len;
	} ans;
	void upd(int a, int b, int len) {
		if (a + b + len < ans.a + ans.b + ans.len) ans = { a, b, len };
	}
	int inff = 1e8;
	void Main() {
		// cerr << "??\n";
		ans = { inff, inff, inff };
			// if (len == 8) cerr << "????\n";
		for (int len = n; Cost(len, n) <= m; len++) {
			if (len > 200) break;
			int cost = Cost(len, n);
			if (cost == m) {
				for (int i = 1; i <= len; i++) putchar('1');
				putchar('\n');
				return;
			}
			for (int a = 0; Cr(a) + cost <= m; a++) {
				int cr = Cr(a);
				// if (len == 8 && a <= 47) cerr << "?? " << len << " " << a << "\n";
				for (int b = 0; Cl(b, a + len) + cr + cost <= m; b++) {
					int tot = Cl(b, a + len) + cr + cost;
					// if (len == 8 && b == 47) cerr << "? " << a << " " << (tot == m) << "\n";
					if (tot == m) upd(a, b, len);
				}
				// if (a % 10 == 0) cerr << m << " " << a << " " << len << ", " << Cost(len, n) << " " << n << "\n";
			}
		}
		if (ans.a != inff) {
			for (int i = 1; i <= ans.b; i++) putchar('0');
			for (int i = 1; i <= ans.len; i++) putchar('1');
			for (int i = 1; i <= ans.a; i++) putchar('0');
			putchar('\n');
		}
		else {
			puts("Impossible");
		}
	}
}
void Solve() {
	scanf("%d%d%s", &n, &m, s + 1);
	int mark0 = 1, mark1 = 1;
	for (int i = 1; i <= n; i++) mark0 &= s[i] == '0', mark1 &= s[i] == '1';
	if (n <= 15 && Tid <= 3) return BFA::Main(), void();
	if (mark0) return BFB::Main(), void();
	if (mark1) return BFC::Main(), void();
}
int main() {
	scanf("%d%d", &Tid, &T);
	while (T--) Solve();
	return 0;
}