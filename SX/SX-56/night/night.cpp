#include <bits/stdc++.h>
using namespace std;
int c,t,n,m,a[255],b[255];
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &c, &t);
	while (t--){
		scanf("%d%d", &n, &m);
		int aa = 0,bb = 0;
		for (int i = 1;i <= n;i++)
			scanf("%d", &a[i]),aa ^= a[i];
		for (int i = 1;i <= m;i++)
			scanf("%d", &b[i]),bb ^= b[i];
		if (aa == bb){
			puts("Yes");
			for (int i = n;i > m;i--)
				printf("1 ");
			puts("");
		}
		else puts("No");
	}
	return 0;
}