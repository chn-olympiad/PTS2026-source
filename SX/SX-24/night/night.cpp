#include<bits/stdc++.h>
using namespace std;
#define N 263
typedef long long ll;
int D,T,n,m,a[N],b[N],xa,xb,c[5000],d[5000];

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&D,&T);
	while(T--){
		scanf("%d%d",&n,&m);xa=xb=0;
		for(int i=1;i<=n;i++)scanf("%d",a+i),xa^=a[i];
		for(int j=1;j<=m;j++)scanf("%d",b+j),xb^=b[j];
		if(xa!=xb){printf("No\n");continue;}
		if(D==3||m==1){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)printf("1 ");
			printf("\n");
		}
		else if(D==1||D==2||n-m<=16){
			bool ff=0;
			for(int s=0;s<(1<<(n-m))&&!ff;s++){
				int l=500,r=l+n-1;
				for(int i=1;i<=n;i++)c[l+i-1]=a[i];
				for(int i=0;i<n-m;i++){
					if((s>>(n-m-i-1))&1){
						c[--l]=c[r--]^c[r--];
					}
					else{
						c[++r]=c[l++]^c[l++];
					}
				}
				bool f=1;
				for(int i=l;i<=r;i++){
					if(c[i]!=b[i-l+1]){f=0;break;}
				}
				if(f){
					printf("Yes\n");
					for(int i=0;i<n-m;i++)
						printf("%d ",((s>>(n-m-i-1))&1)+1);
					printf("\n");ff=1;
				}
			}
			if(!ff)printf("No\n");
		}
		else if(D==4||D==5||D==6||m==2){
			c[0]=0;bool ff=0;
			for(int i=1;i<=n;i++)c[i]=c[i-1]^a[i];
			for(int l=1;l<=n&&!ff;l++){
				for(int r=l;r<=n&&!ff;r++){
					if((c[r]^c[l-1])==b[1]){
						printf("Yes\n\n");ff=1;
					}
					else if((c[r]^c[l-1])==b[2]){
						printf("Yes\n\n");ff=1;
					}
				}
			}
			if(!ff)printf("No\n");
		}
		else printf("No\n");
	}
	return 0;
}