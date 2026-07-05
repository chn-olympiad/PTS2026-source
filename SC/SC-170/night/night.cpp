#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
const int N=1009;
int a[N],b[N];
int tmp[N],l,r;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)scanf("%d",&b[i]);
		if(c<=2){
			for(int i=0;i<1<<(n-m);i++){
				for(int j=1;j<=n;j++)tmp[n+j]=a[j];
				l=n+1,r=n*2;
				for(int j=0;j<n-m;j++){
					if(i>>j&1){
						int a=tmp[r--];a^=tmp[r--];
						tmp[--l]=a;
					}else{
						int a=tmp[l++];a^=tmp[l++];
						tmp[++r]=a;
					}
				}
				bool f=1;
				for(int j=1;j<=m;j++){
					if(b[j]!=tmp[l++]){f=0;break;}
				}
				if(f){
					printf("Yes\n");
					for(int j=0;j<n-m;j++)printf("%d ",(i>>j&1)+1);
					puts("");
					break;
				}
				if(i==(1<<(n-m))-1)printf("No\n");
			}
		}else{
			int sum=0;
			for(int i=1;i<=n;i++)sum^=a[i];
			if(sum==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)printf("1 ");
				printf("\n");
			}else printf("No\n");
		}
	}
}