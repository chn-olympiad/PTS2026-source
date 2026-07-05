#include <iostream>
#include <cstdio>
using namespace std;
int C,T;
int n,m,a[255],b[255],p[25];
void solve(){
	int i,j,csum=0;
	bool f=1;
	scanf("%d%d",&n,&m);
	for(i=1;i<=n;i++){
		scanf("%d",&a[i]);
	}
	for(i=1;i<=m;i++){
		scanf("%d",&b[i]);
	}
	if(n==m){
		for(i=1;i<=m;i++){
			if(a[i]!=b[i]){
				printf("No\n");
				return;
			}
		}
		printf("Yes\n\n");
		return;
	}
	printf("Yes\n");
	for(i=1;i<=n-m;i++){
		printf("1 ");
	}
	printf("\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		solve();
	}
	return 0;
}
