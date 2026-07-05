#include <bits/stdc++.h>
using namespace std;

const int N = 255;
map<vector<int>, int> dp;
vector<int> k;
int n, m;
int x[N], y[N];

int dfs(int x, vector<int> w) {
	if(x == m) {
		for (int i = 0; i < m; i++) {
			if(w[i] != y[i + 1]) return dp[w] = 0;
		}
		dp[w] = 1;
		return dp[w];
	}
	vector<int> w1(x);
	for (int i = 2; i < x; i++)w1[i - 2] = w[i];
	w1[x - 2] = w[0] ^ w[1];
	if(dfs(x - 1, w1))return dp[w] = dp[w1] << 1;
	else {
		for (int i = 0; i < x - 2; i++)w1[i + 1] = w[i];
		w1[0] = w[x - 1] ^ w[x - 2];
		if(dfs(x - 1, w1))return dp[w] = dp[w1] << 1 | 1;
		else return dp[w] = 0;
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	scanf("%d%d", &c, &t);
	while (t--) {
		scanf("%d%d", &n, &m);
		int ax = 0, bx = 0;
		for (int i = 1; i <= n; i++) {
			scanf("%d", &x[i]);
			ax ^= x[i];
		}
		for (int i = 1; i <= m; i++) {
			scanf("%d", &y[i]);
			bx ^= y[i];
		}
		if(ax != bx) {
			printf("No\n");
			continue;
		}
		if(n <= 16) {
			dp.clear();
			k.clear();
			for (int i = 1; i <= n; i++)k.push_back(x[i]);
			int a = dfs(n, k);
			if(a) {
				printf("Yes\n");
				while(a > 1) {
					printf("%d ", (a & 1) + 1);
					a >>= 1;
				}
				printf("\n");
			}else{
				printf("No\n");
			}
			continue;
		}
		printf("No\n");
	}
	return 0;
}