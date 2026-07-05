#include<bits/stdc++.h>
using namespace std;
const int N=255;
int C,T,n,m,a[N],b[N],c[N],l,r;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=0;i<n;i++) scanf("%d",&a[i]);
		for(int i=0;i<m;i++) scanf("%d",&b[i]);
		if(m==1){
			int sum=0;
			for(int i=0;i<n;i++) sum^=a[i];
			if(sum!=b[0]) printf("No\n");
			else{
				printf("Yes\n");
				for(int i=0;i<(n-m);i++) printf("1 ");
				puts("");
			}
			continue;
		}
		bool op=0;
		for(int s=0;s<=(1<<(n-m))-1&&!op;s++){
			for(int i=0;i<n;i++) c[i+n]=a[i];
			l=n,r=2*n-1;
			for(int i=0;i<(n-m);i++){
				if((s>>i)&1){
					c[l-1]=c[r]^c[r-1];
					l--; r-=2;
				}else{
					c[r+1]=c[l]^c[l+1];
					l+=2; r++;
				}
			}
			op=1;
			for(int i=0,j=l;i<=m&&j<=r&&op;i++,j++)
				if(c[j]!=b[i]) op=0;
			if(op){
				printf("Yes\n");
				for(int i=0;i<(n-m);i++){
					printf("%d ",((s>>i)&1)+1);
				}
				puts("");
			}
		}
		if(!op) printf("No\n");
	}
	return 0;
}