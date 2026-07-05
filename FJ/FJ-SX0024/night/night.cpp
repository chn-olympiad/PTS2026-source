#include <bits/stdc++.h>
using namespace std;
const int N = 257;

int a[N], b[N];

int n, m;

namespace Method1 {
inline void solve() {
	for (int s = 0; s < (1 << (n - m)); ++s) {
		deque<int> q(a + 1, a + n + 1);

		for (int i = 0; i < n - m; ++i) {
			if (s >> i & 1)
				q.emplace_front(q[n - i - 1] ^ q[n - i - 2]), q.pop_back(), q.pop_back();
			else
				q.emplace_back(q[0] ^ q[1]), q.pop_front(), q.pop_front();
		}

		bool flag = true;

		for (int i = 1; i <= m; ++i)
			if (q[i - 1] != b[i]) {
				flag = false;
				break;
			}

		if (flag) {
			puts("Yes");

			for (int i = 0; i < n - m; ++i)
				printf("%d ", (s >> i & 1) + 1);

			puts("");
			return;
		}
	}

	puts("No");
}
} // namespace Method1

namespace Method2 {
inline void solve() {
	int res = 0;

	for (int i = 1; i <= n; ++i)
		res ^= a[i];

	if (res == b[1]) {
		puts("Yes");

		for (int i = 1; i <= n - m; ++i)
			printf("1 ");

		puts("");
	} else
		puts("No");
}
} // namespace Method2

namespace Method3 {
inline void solve() {
	
}
} // namespace Method3

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int testid, T;
	scanf("%d%d", &testid, &T);

	while (T--) {
		scanf("%d%d", &n, &m);

		for (int i = 1; i <= n; ++i)
			scanf("%d", a + i);

		for (int i = 1; i <= m; ++i)
			scanf("%d", b + i);

		if (n <= 16 && m <= 16)
			Method1::solve();
		else if (m == 1)
			Method2::solve();
		else 
			Method3::solve();
	}

	return 0;
}