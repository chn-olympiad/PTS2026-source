#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int c, T, n, m, a[255], b[255];
void solve() {
	scanf("%d %d", &n, &m);
	int xora = 0;
	for (int i = 1; i <= n; i ++) {
		scanf("%d", &a[i]);
		xora ^= a[i];
	}
	for (int i = 1; i <= m; i ++)
		scanf("%d", &b[i]);
	if (m == 1) {
		if (b[1] == xora) {
			printf("Yes\n");
			for (int i = 1; i <= n - m; i ++)
				printf("1 ");
			printf("\n");
		} else {
			printf("No\n");
		}
		return;
	}
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d %d", &c, &T);
    while (T--) solve();
    return 0;
}
