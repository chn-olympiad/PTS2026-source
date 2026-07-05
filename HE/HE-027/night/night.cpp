#include<bits/stdc++.h>
using namespace std;
int cs,cases,n,m,a[300],b[300],c[300];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&cs,&cases);
	for(;cases;--cases){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;++i){
			scanf("%d",&b[i]);
		}
		if(cs==3){
			int tem=0;
			for(int i=1;i<=n;++i){
				tem^=a[i];
			}
			if(tem==b[1]){
				printf("Yes\n");
				for(int i=n-m;i;--i){
					printf("1 ");
				}
				printf("\n");
			}else{
				printf("No\n");
			}
			continue;
		}
		if(n==m){
			for(int i=1;i<=n;++i){
				if(a[i]^b[i]){
					printf("No\n");
					goto placec;
				}
			}
			printf("Yes\n\n");
			placec:;
			continue;
		}
		for(int i=0;i<(1<<(n-m));++i){
			for(int j=1;j<=n;++j){
				c[150+j]=a[j];
			}
			int fr=151,ed=150+n;
			for(int j=n-m-1;~j;--j){
				if((i>>j)&1){
					--fr;
					c[fr]=c[ed]^c[ed-1];
					ed-=2;
				}else{
					++ed;
					c[ed]=c[fr]^c[fr+1];
					fr+=2;
				}
			}
			for(int j=fr,k=1;j<=ed;++j,++k){
				if(c[j]^b[k])
				goto placea;
			}
			printf("Yes\n");
			for(int j=n-m-1;~j;--j){
				printf("%d ",((i>>j)&1)+1);
			}
			printf("\n");
			goto placeb;
			placea:;
		}
		printf("No\n");
		placeb:;
	}
	return 0;
}