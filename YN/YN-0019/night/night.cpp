#include<bits/stdc++.h>
using namespace std;
int a[510],b[510];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--){
		int n,m;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(n==m){
			bool ok=true;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					printf("No\n");
					ok=false;
					break;
				}
			}
			if(ok){
				printf("Yes\n\n");
			}
		}else{
			printf("No\n");
		}
	}
	return 0;
}
