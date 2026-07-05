#include <iostream>
using namespace std;
const int N=260;
int c,T,n,m,a[N],b[N],s,num[N<<4],*t=num+(N<<2),f;
inline bool calc(int num[]){
	for(int i=1;i<=m;++i)if(b[i]!=num[i])return 0;
	return 1;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("nignt.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);s=f=0;
		for(int i=1;i<=n;++i)scanf("%d",&a[i]),s^=a[i];
		for(int i=1;i<=m;++i)scanf("%d",&b[i]),s^=b[i];
		if(s){printf("No\n");continue;}
		if(m==1){
			printf("Yes\n");
			for(int i=1;i<=n-m;++i)printf("1 ");
			printf("\n");
			continue;
		}else if(c<=2 || (n-m)<=18){
			for(int s=1<<(n-m),l=1,r=n;s;--s,l=1,r=n){
				for(int i=1;i<=n;++i)t[i]=a[i];
				for(int i=0;i<n-m;++i)
					if(s>>i&1)t[--l]=t[r]^t[r-1],r-=2;
					else      t[++r]=t[l]^t[l+1],l+=2;
				if(!calc(t+l-1))continue;
				printf("Yes\n");
				for(int i=0;i<n-m;++i)printf("%d ",1+(s>>i&1));
				printf("\n");f=1;
				break;
			}
			if(!f)printf("No\n");
		}else printf("No\n");
	}
	return 0;
}
