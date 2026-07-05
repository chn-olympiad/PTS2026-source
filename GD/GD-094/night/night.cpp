#include <bits/stdc++.h>
using namespace std;

const int MAXN = 250 + 5;

int C, T, n, m;
int a[MAXN], b[MAXN];
int t[MAXN];
bool flag;

void dfs(int d) {
	if (flag) return;
	if (d > n - m) {
		deque<int> q;
		for (int i = 1; i <= n; i++) q.push_back(a[i]);
		for (int i = 1; i <= n - m; i++) {
			int tmp = 0;
			if (t[i] == 1) {
				tmp = q.front();
				q.pop_front();
				tmp ^= q.front();
				q.pop_front();
				q.push_back(tmp);
			}
			else {
				tmp = q.back();
				q.pop_back();
				tmp ^= q.back();
				q.pop_back();
				q.push_front(tmp);
			}
		}
		for (int i = 1; i <= m; i++) {
			if (b[i] != q.front()) return;
			q.pop_front();
		}
		flag = true;
		printf("Yes\n");
		for (int i = 1; i <= n - m; i++) printf("%d ", t[i]);
		printf("\n");
		return;
	}
	t[d] = 1;
	dfs(d + 1);
	t[d] = 2;
	dfs(d + 1);
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &C, &T);
	while (T--) {
		scanf("%d%d", &n, &m);
		for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
		for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
		if (m == 1) {
			int sum = 0;
			for (int i = 1; i <= n; i++) sum ^= a[i];
			if (sum != b[1]) {
				printf("No\n");
			}
			else {
				printf("Yes\n");
				for (int i = 1; i <= n - 1; i++)
					printf("1 ");
				printf("\n");
			}
			continue;
		}
		flag = false;
		dfs(1);
		if (!flag) printf("No\n");
	}
	return 0;
}

