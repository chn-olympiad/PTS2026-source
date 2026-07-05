#include <bits/stdc++.h>
using namespace std;
int C, T, n, m;
deque<int> a, b, c;
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &C, &T);
	while (T --) {
		scanf("%d%d", &n, &m);
		if (m == 1) {
			int sm = 0;
			for (int i = 1; i <= n; i ++) {
				int v;
				scanf("%d", &v);
				sm ^= v;
			}
			int bv;
			scanf("%d", &bv);
			if (sm == bv) {
				puts("Yes");
				for (int i = 1; i <= n - m; i ++) printf("1 ");
				putchar('\n');
			} else puts("No");
		} else {
			a.clear();
			for (int i = 1; i <= n; i ++) {
				int v;
				scanf("%d", &v);
				a.push_back(v);
			}
			b.clear();
			for (int i = 1; i <= m; i ++) {
				int v;
				scanf("%d", &v);
				b.push_back(v);
			}
			for (int i = 0; i < (1 << (n - m)); i ++) {
				c = a;
				for (int j = 0; j < n - m; j ++) {
					int d = i >> j & 1;
					if (d == 0) {
						int x = c.front();
						c.pop_front();
						int y = c.front();
						c.pop_front();
						c.push_back(x ^ y);
					} else {
						int x = c.back();
						c.pop_back();
						int y = c.back();
						c.pop_back();
						c.push_front(x ^ y);
					}
				}
				if (c == b) {
					puts("Yes");
					for (int j = 0; j < n - m; j ++) {
						int d = i >> j & 1;
						printf("%d ", d + 1);
					}
					putchar('\n');
					goto _continue;
				}
			}
			puts("No");
		}
		_continue:;
	}
	return 0;
}
