#include<bits/stdc++.h>
using namespace std;
const int N=1000;
int n,m,a[N],b[N],c[N],t[N],ans[N],op[N],bj;
void dg(int x,int l,int r){
	if(x>n-m){
		for(int i=1;i<=m;i++){
			if(b[i]!=a[l+i-1])
			return ;
		}
		bj=1;
		for(int i=1;i<=n-m;i++)
		ans[i]=op[i];
		return ;
	}
	op[x]=1;
	a[r+1]=(a[l]^a[l+1]);
	dg(x+1,l+2,r+1);
	a[r+1]=t[r+1];
	
	op[x]=2;
	a[l-1]=(a[r]^a[r-1]);
	dg(x+1,l-1,r-2);
	a[l-1]=t[l-1];
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=n+1;i<=n*2;i++)
		scanf("%d",&a[i]),t[i]=a[i];
		for(int i=1;i<=m;i++)
		scanf("%d",&b[i]);
		if(n==m){
			bool bz=0;
			for(int i=1;i<=n;i++){
				if(a[i-n]!=b[i]){
					bz=1;
					break;
				}
			}
			if(!bz)
			printf("Yes\n\n");
			else printf("No\n");
			continue; 
		}
		if(m==1){
			int x=0;
			for(int i=n+1;i<=n*2;i++)
			x^=a[i];
			if(x!=b[1])printf("No\n");
			else{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
				printf("1 ");
				printf("\n");
			}
			continue;
		}
		bj=0;
		dg(1,n+1,2*n);
		if(bj){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
			printf("%d ",ans[i]);
			printf("\n");
		}
		else printf("No\n");
	}
	return 0;
}
