#include "perm.h"

void init(int c, int t) {
	return;
}

std::vector<int> perm(int n) {
	int a[30010], b[30010], c[30010], num1[30010], num2[30010];
	bool flag[30010];
	std::vector<int> p(n);
	a[0] = b[n - 1] = -1;
	for (int i = 0; i < n; ++i) {
		if (i != 0) a[i] = query(0, i);
		if (i != n - 1) b[i] = query(i, n - 1);
		c[i] = query(i, i);
		num1[i] = num2[i] = 0;
		flag[i] = 0;
	}
	for (int i = 0; i < n; ++i) if (c[i] == 1) flag[i] = 1, p[i] = 0;
	for (int i = n - 3; i >= 0; --i) {
		if (b[i] != b[i + 1])
			flag[i] = 1, p[i] = b[i + 1], num1[b[i + 1]]++;
	}
	for (int i = 2; i < n; ++i) {
		if (a[i] != a[i - 1])
			flag[i] = 1, p[i] = a[i - 1], num2[a[i - 1]]++;
	}
	for (int i = n - 2; i >= 0; --i) {
		if (b[i] != b[i + 1]) for (int j = 1; j < b[i]; ++j)
			if(! num1[j]) for (int k = i; k < n; ++k) if (! flag[i])
				flag[i] = 1, p[i] = j, num1[j]++;
	}
	for (int i = 1; i < n; ++i) {
		if (a[i] != a[i - 1]) for (int j = 1; j < a[i]; ++j)
			if(! num2[j]) for (int k = i; k >= 0; --k) if (! flag[i])
				flag[i] = 1, p[i] = j, num2[j]++;
	}
	for (int i = 0; i < n; ++i) if (! flag[i]) p[i] = n - 1;
	return p;
}
