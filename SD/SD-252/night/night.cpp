#include<bits/stdc++.h>
using namespace std;
int a[260],b[260];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t,n,m,x;
	scanf("%d%d",&c,&t);
	while(t--){
		x=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
			x^=a[i];
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		if(m==1){
			if(b[1]==x){
				puts("Yes");
				for(int i=1;i<n;i++)cout<<"1 ";
				puts("");
			}else puts("No");
		}else{
			puts("Yes");
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			puts("");
		}
	}
	return 0;
}
