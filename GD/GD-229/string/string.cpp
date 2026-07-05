#include<bits/stdc++.h>
using namespace std;
#define N 205
int n, m, i, j, k, h, c, g, T, q, f[N*N], to[N*N];
char a[N*N];
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &c, &T);
	while (T--) {
		scanf("%d%d%s", &n, &k, a+1);
		if (1) {
			m = n*(n+1)/2-1;
			if (m > k) printf("Impossible\n");
			else {
				k -= m, q = n;
				for (i=n+1; k>m; i++) {
					q = min(q+1, n-1);
					if (k >= q) k -= q, a[i] = '0';
					else a[i] = '1', q = 0; 
				}
				memset(f, 9, sizeof(f));
				f[0] = 0;
				int js = 0;
				for (js=0, j=n-1; j<=k; j+=n-1) js++, f[j] = js, to[j] = j-n+1;
				for (j=1; j<=n; j++) {
					g = j*(j+1)/2-(j==n);
					for (h=g; h<=k; h++) {
						if (f[h-g]+1+j<f[h]) f[h] = f[h-g]+1+j, to[h] = h-g;
					}
				}
				for (j=k; j; j=to[j]) {
					a[i++] = '1';
					for (h=1; h<f[j]-f[to[j]]; h++) a[i++] = '0';
				}
				for (j=1; j<i; j++) printf("%c", a[j]);
				printf("\n");
			}
		}
	}
	
	return 0; 
}
