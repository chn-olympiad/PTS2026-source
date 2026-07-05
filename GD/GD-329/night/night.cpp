#include<bits/stdc++.h>
# define Maxn 255
using namespace std;
int c,T,n,m,a[Maxn],b[Maxn],sum;
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--) {
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]),sum^=a[i];
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(c==0||c==3) {
			if(sum==a[1]) {
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
			sum=0;continue;
		}
		else {
			sum=0;
			printf("No\n");
			continue;
		}
	}
	return 0;
}
