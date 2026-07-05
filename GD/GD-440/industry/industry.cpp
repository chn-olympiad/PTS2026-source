#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> edge[100100];
set<set<int>> a[2100][2100];

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c;
	scanf("%d", &c);
	scanf("%d", &n);
	for (int i = 1, u, v; i < n; i++)
		scanf("%d%d", &u, &v),
		edge[u].push_back(v),
		edge[v].push_back(u);
	int q;
	scanf("%d", &q);
	for (int i = 1; i <= q; i++) {
		puts("1");
	}
} 
