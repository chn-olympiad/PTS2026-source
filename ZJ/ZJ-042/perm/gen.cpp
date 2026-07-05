#include <bits/stdc++.h>
int main() {
	int n, c[30720];
	std::mt19937_64 rng(__builtin_ia32_rdtsc());
	scanf("%d", &n);
	for(int i = 0; i < n; i++)
		c[i] = i;
	printf("0 10\n");
	for(int i = 10; i--; ) {
		std::shuffle(c, c + n, rng);
		printf("%d\n", n);
		for(int i = 0; i < n; i++)
			printf("%d ", c[i]);
		printf("\n");
	}
	return 0;
}
