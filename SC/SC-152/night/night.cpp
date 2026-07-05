
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int N = 310;
int a[N], b[N];
int C, T;
int n, m;

//st1_2
int q[2 * N], l, r;
void st1_2() {
	int flag;
	for (int i = 0; i < 1 << (n - m); ++i) {
		l = 300, r = 299;
		for (int j = 1; j <= n; ++j) {
			q[++r] = a[j];
		}
		for (int j = 0; j < (n - m); ++j) {
			if (((i >> j) & 1) == 0) {
				q[++r] = q[l] ^ q[l + 1];
				l += 2;
			} else {
				q[--l] = q[r - 1] ^ q[r];
				r -= 2;
			}
		}
		flag = 1;
		for (int j = l, k = 1; j <= r && k <= m; ++j, ++k) {
			if (q[j] != b[k])	flag = 0;
		}
		if (flag) {
			printf("Yes\n");
			for (int j = 0; j < (n - m); ++j) {
				printf("%lld ", ((i >> j) & 1) + 1);
			}
			printf("\n");
			return ;
		}
	}
	printf("No\n");
}

//st3
void st3() {
	int sm = 0;
	for (int i = 1; i <= n; ++i) {
		sm ^= a[i];
	}
	if (sm == b[1]) {
		printf("Yes\n");
		for (int i = 1; i <= n - m; ++i) {
			printf("1 ");
		}
		printf("\n");
	} else {
		printf("No\n");
	}
}

//st4
void st4() {
	int sm1 = 0, sm2 = 0;
	for (int i = 1; i <= n; ++i) {
		sm1 ^= a[i];
	}
	for (int i = 1; i <= m; ++i) {
		sm2 ^= b[i];
	}
	if (sm1 == sm2) {
		printf("Yes\n");
		for (int i = 1; i <= n - m; ++i) {
			printf("1 ");
		}
		printf("\n");
	} else {
		printf("No\n");
	}
}

//st114514
void st114514() {
	int sm1 = 0, sm2 = 0;
	for (int i = 1; i <= n; ++i) {
		sm1 ^= a[i];
	}
	for (int i = 1; i <= m; ++i) {
		sm2 ^= b[i];
	}
	if (sm1 == sm2) {
		printf("Yes\n");
		for (int i = 1; i <= n - m; ++i) {
			printf("1 ");
		}
		printf("\n");
	} else {
		printf("No\n");
	}
}

signed main() {
	freopen("night.in", "r" , stdin);
	freopen("night.out", "w" , stdout);
	scanf("%lld%lld", &C, &T);
	while (T--) {
		scanf("%lld%lld", &n, &m);
		for (int i = 1; i <= n; ++i) {
			scanf("%lld", &a[i]);
		}
		for (int i = 1; i <= m; ++i) {
			scanf("%lld", &b[i]);
		}
		if (C <= 2) {
			st1_2();
		} else if (C == 3) {
			st3();
		} else if (C == 4) {
			st4();
		} else {
			st114514();
		}
	}
	return 0;
}
