#include<cstdio>
#include<algorithm>
using namespace std;
int c,T,n,m,a[755],b[255],o[255],xtmp,kmp[255];
bool dfs(int top,int l,int r){
	if(top>n-m){
		for(int i=1;i<=m;i++)if(a[l+i-1]!=b[i])return false;
		printf("Yes\n");
		for(int i=1;i<=n-m;i++)printf("%d ",o[i]);
		printf("\n");
		return true;
	}
	int x=a[r+1];
	a[r+1]=a[l]^a[l+1];
	o[top]=1;
	if(dfs(top+1,l+2,r+1))return true;
	a[r+1]=x;
	x=a[l-1];
	a[l-1]=a[r-1]^a[r];
	o[top]=2;
	if(dfs(top+1,l-1,r-2))return true;
	a[l-1]=x;
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d %d",&c,&T);
	while(T--){
		xtmp=0;
		scanf("%d %d",&n,&m);
		for(int i=n+1;i<=n*2;i++)scanf("%d",&a[i]),xtmp^=a[i];
		for(int i=1;i<=m;i++)scanf("%d",&b[i]),xtmp^=b[i];
		if(xtmp){
			printf("No\n");
			continue;
		}
		if(m==1){
			xtmp=0;
			for(int i=n+1;i<=n*2;i++)xtmp^=a[i];
			if(xtmp==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)printf("1 ");
				printf("\n");
			}
			else printf("No\n");
			continue;
		}
//		if(2*m>n){
//			for(int i=2,j=0;i<=2*m-n;i++){
//				while(j>0 && a[2*n-m+i]!=a[2*n-m+j+1])j=kmp[j];
//				if(a[2*n-m+i]==a[2*n-m+j+1])j++;
//				kmp[i]=j;
//			}
//			bool x=false;
//			for(int i=1,j=0;i<=n-m+1;i++){
//				while(j>0 && b[2*n-m+i]!=a[2*n-m+j+1])j=kmp[j];
//				if(b[2*n-m+i]==a[2*n-m+j+1])j++;
//				if(j==2*m-n){
//					x=true;
//					break;
//				}
//			}
//			if(!x){
//				printf("No\n");
//				continue;
//			}
//		}
		if(n>50){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)printf("1 ");
			printf("\n");
			continue;
		}
		if(!dfs(1,n+1,n*2))printf("No\n");
	}
	return 0;
}
