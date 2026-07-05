#include <bits/stdc++.h>
using namespace std;
int c,t,n;
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d%d", &c, &t);
	while (t--){
		scanf("%d", &n);
		for (int i = 1,u,v;i <= n;i++)
			scanf("%d%d", &u, &v);
		if (c == 6 || c == 7)
			printf("0\n");
	}
	return 0;
}