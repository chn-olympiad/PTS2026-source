#include <bits/stdc++.h>
using namespace std;

const int N = 260;
int c, T, n, m, a[N], b[N], ta[N], op[N], ans[N];
bool flag;

void dfs(int it) {
	if(it == n - m + 1) {
		if(flag) return;
		int itl = n + 1, itr = n * 2;
		for(int i = n + 1; i <= n * 2; i++)
			ta[i] = a[i - n];
		for(int i = 1; i <= n - m; i++) {
			if(op[i] == 1) {
				ta[++itr] = ta[itl] ^ ta[itl + 1];
				itl += 2;
			} else {
				ta[--itl] = ta[itr] ^ ta[itr - 1];
				itr -= 2;
			}
		}
		bool t = 1;
		for(int i = 1; i <= m; i++) {
			if(b[i] != ta[itl + i - 1]) {
				t = 0;
				break;
			}
		}
		if(t) {
			flag = 1;
			for(int i = 1; i <= n - m; i++)
				ans[i] = op[i];
		}
		return;
	}
	op[it] = 1;
	dfs(it + 1);
	op[it] = 2;
	dfs(it + 1);
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &c, &T);
	while(T--) {
		scanf("%d%d", &n, &m);
		for(int i = 1; i <= n; i++)
			scanf("%d", &a[i]);
		for(int i = 1; i <= m; i++)
			scanf("%d", &b[i]);
		if(c <= 2) { // 8pts
			flag = 0;
			dfs(1);
			if(flag) {
				puts("Yes");
				for(int i = 1; i <= n - m; i++)
					printf("%d ", ans[i]);
				puts("");
			} else puts("No");
		} else { // 4pts
			int val = 0;
			for(int i = 1; i <= n; i++)
				val ^= a[i];
			if(val == b[1]) {
				puts("Yes");
				for(int i = 1; i <= n - m; i++)
					printf("1 ");
				puts("");
			} else puts("No");
		}
	}
	return 0;
}
