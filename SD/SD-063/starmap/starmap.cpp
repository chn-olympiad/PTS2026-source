#include "starmap.h"
#include <bits/stdc++.h>
const int N = 20;
using namespace std;
void init(int c, int t) {
    return;
}
bool c[N][N];
int a[N];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	for (int i = 1; i <= n; i++) a[i] = i;
	for (int i = 0; i < m; i++) {
		c[u[i]][v[i]] = 1;
	}
	int ans = m, res = m;
	for (int i = 1; i <= 1e5; i++) {
		random_shuffle(a + 1, a + n + 1);
		sort(a + 1, a + k + 1);
		for (int j = 1; j <= k; j++) {
			for (int o = 1; o < j; o++) {
				if (c[a[o]][a[j]]) res--;
				else res++;
				c[a[o]][a[j]] ^= 1;
			}
		}
		ans = max(ans, res);
	}
	report(ans);
}
