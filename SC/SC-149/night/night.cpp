#include<bits/stdc++.h>
using namespace std;
const int N=500;
int n,m,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		int sum=0;
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int j=1;j<=m;j++)
			scanf("%d",&b[j]);
		for(int i=1;i<=n;i++)
			sum^=a[i];
		for(int i=1;i<=m;i++)
			sum^=b[i];
		if(sum==0){
			printf("Yes\n");
			if(m==1){
				for(int i=1;i<=n-m;i++)
					printf("1");
			}
			printf("\n");
		}
		else
			printf("No\n\n");
	}
	return 0;
}