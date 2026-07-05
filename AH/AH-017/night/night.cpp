#include<bits/stdc++.h>
using namespace std;
const int N=255;
int id,T,n,m,a[N],b[N],c[N*10],ans[N];
void sub1(){
	int d=n-m;int D=1<<d;
	bool flg=0;
	for(int i=0;i<D;i++){
		int L=300,R=300+n-1;
		for(int j=1;j<=n;j++)c[L+j-1]=a[j];
		for(int j=0;j<d;j++){
			ans[j]=((i>>j)&1)+1;
			if(ans[j]==1)c[++R]=c[L]^c[L+1],L+=2;
			else c[--L]=c[R]^c[R-1],R-=2;
		}
		// printf("%d %d %d\n",i,c[L],c[L+1]);
		// for(int j=0;j<n;j++)if((c[L+1]>>j)&1)printf("%d ",j+1);
		// printf("\n");
		bool f=1;
		for(int j=0;j<m;j++)f&=(b[j+1]==c[L+j]);
		if(f){
			flg=1;break;
		}
	}
	if(flg){
		printf("Yes\n");
		for(int i=0;i<d;i++)printf("%d ",ans[i]);
		printf("\n");
	}
	else{
		printf("No\n");
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d %d",&id,&T);
	while(T--){
		scanf("%d %d",&n,&m);
		for(int i=1;i<=n;i++)scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)scanf("%d",&b[i]);
		if(n==m){
			bool flg=1;
			for(int i=1;i<=n;i++)flg&=a[i]==b[i];
			if(flg)printf("Yes\n\n");
			else printf("No\n");
			continue;
		}
		if(n-m<=18){
			sub1();
			continue;
		}
		if(m==1){
			int x=b[1];
			for(int i=1;i<=n;i++)x^=a[i];
			if(x){
				printf("No\n");
			}
			else{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)printf("1 ");
				printf("\n");
			}
			continue;
		}
	}
	return 0;
}