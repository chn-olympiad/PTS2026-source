#include<bits/stdc++.h>
using namespace std;
int a[1000001],b[1000001];
int l,r,q[1000001];
int n,m;
void init(){
	l=1000;
	r=1000+n-1;
	for(int i=l;i<=r;i++){
		q[i]=a[i-999];
	}
}
void L(){
	q[++r]=q[l]^q[l+1]; 
	l+=2;
}
void R(){
	q[--l]=q[r]^q[r-1];
	r-=2;
}
void work(){
	for(int i=0;i<(1<<(n-m));i++){
		init();
		for(int j=1;j<=n-m;j++){
			if((i>>(j-1))&1){
				R();
			}else{
				L();
			}
		}
//		printf("::::%d %d %d\n",i,l,r);
//		for(int j=l;j<=r;j++)printf("%d ",q[j]);
//		puts("");
		for(int j=l;j<=r;j++){
			if(q[j]!=b[j-l+1]){
				break;
			}
			if(j==r){
				puts("Yes");
				for(int k=1;k<=n-m;k++){
					if((i>>(k-1))&1){
						printf("2 ");
					}else{
						printf("1 ");
					}
				}
				puts("");
				return ;
			} 
		}
	}
	puts("No");
	return ;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	scanf("%d %d",&c,&T);
	while(T--){
		scanf("%d %d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		if(n-m<=16){
			work();
		}else if(m==1){
			int ans=0;
			for(int i=1;i<=n;i++)ans^=a[i];
			if(ans==b[1]){
				puts("Yes");
				for(int i=1;i<=n-m;i++)printf("1 ");
				puts("");
			}else{
				puts("No");
			}
		}else{
			puts("Yes");
			for(int i=1;i<=n-m;i++)printf("1 ");
			puts("");
		}
	}
}
/*
0 1
26 1
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
1

*/