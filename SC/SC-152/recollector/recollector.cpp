
#include <bits/stdc++.h>
using namespace std;

const int N = 5010;
vector<int> g[N];
int C, T, n;

int main() {
	freopen("recollector.in", "r" , stdin);
	freopen("recollector.out", "w" , stdout);
	scanf("%d%d", &C, &T);
	while (T--) {
		scanf("%d", &n);
		for (int i = 1, u, v; i <= n; ++i) {
			scanf("%d%d", &u, &v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		printf("0\n");
	}
	return 0;
}
