#include <bits/stdc++.h>
char *p1, *p2, buf[100000];
#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 100000, stdin), p1 == p2) ? EOF : *p1++)
using namespace std;

template <typename T> void read(T &x) {
    x = 0; char ch = getchar(); int f = 1;
    while (!isdigit(ch)) f = (ch == '-') ? -1 : f, ch = getchar();
    while (isdigit(ch)) x = x * 10 + (ch & 15), ch = getchar();
    x *= f;
}

const int N = 255;
int c, n, m, a[N], b[N];

namespace Sub1 {
	void solve() {
		for (int S = 0; S < (1 << (n - m)); S++) {
			deque <int> now;
			for (int i = 1; i <= n; i++) now.push_back(a[i]);
			for (int i = 0; i < n - m; i++) {
				if (S >> i & 1) {
					int x = now.back(); now.pop_back();
					int y = now.back(); now.pop_back();
					now.push_front(x ^ y);
				} else {
					int x = now.front(); now.pop_front();
					int y = now.front(); now.pop_front();
					now.push_back(x ^ y);
				}
			}
			bool fl = 1;
			for (int i = 1; i <= m; i++) {
				fl &= (now.front() == b[i]);
				now.pop_front();
			}
			if (!fl) continue;
			puts("Yes");
			for (int i = 0; i < n - m; i++) {
				printf("%d", (S >> i & 1) + 1);
				if (i + 1 < n - m) putchar(' ');
			}
			puts("");
			return ;
		}
		puts("No");
	}
}

void solve() {
	read(n), read(m);
	for (int i = 1; i <= n; i++) read(a[i]);
	for (int i = 1; i <= m; i++) read(b[i]);
	if (c <= 2) return Sub1::solve();
	int sum = 0;
	for (int i = 1; i <= n; i++) sum ^= a[i];
	for (int i = 1; i <= n; i++) sum ^= b[i];
	if (sum) {
		puts("No"); return ;
	}
	puts("Yes");
	for (int i = 1; i <= n - m; i++) printf("1 ");
	puts("");
}

signed main() {
//	freopen("night2.in", "r", stdin);
//	freopen("myC.txt", "w", stdout);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
    int T; read(c), read(T);
    while (T--) solve();
    return 0;
}