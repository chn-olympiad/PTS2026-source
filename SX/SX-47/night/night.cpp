#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,m;
int a[255],b[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		int i=1,A=0,B=0;
		scanf("%d%d",&n,&m);
		for(i=1;i<=n;i++){
			scanf("%d",&a[i]);
			A=A^a[i];
		}
		for(i=1;i<=m;i++){
			scanf("%d",&b[i]);
			B=B^b[i];
		}
		if(A!=B){
			printf("No\n");
			continue;
		}
			printf("Yes\n");
			for(i=1;i<=n-m;i++){
				printf("1 ");
			}
			printf("\n");
			continue;
	}
	return 0;
}
