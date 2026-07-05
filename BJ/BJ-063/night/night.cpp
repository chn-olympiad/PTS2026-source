#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;
const int N=260,M=1010;
int n,m;
int a[N],b[N],c[N];
inline bool cmp(int m,int l){
	for(int i=1,j=l;i<=m;++i,++j)
		if(b[i]!=c[j])
			return 0;
	return 1;
}
inline void solve1(){
	int len=n-m;
	//printf("len=%d\n",len);
	for(int state=0;state<1<<len;++state){
		//printf("state=%d\n",state);
		for(int i=1;i<=n;++i)
			c[i+N]=a[i];
		int l=1+N,r=n+N;
		for(int i=0;i<len;++i)
			if(state>>i&1){
				c[--l]=c[r-1]^c[r];
				r-=2;
			}
			else{
				c[++r]=c[l+1]^c[l];
				l+=2;
			}
		/*for(int i=l;i<=r;++i)
			printf("%d ",c[i]);
		puts("");*/
		if(!cmp(m,l))
			continue;
		puts("Yes");
		for(int i=0;i<len;++i)
			printf("%d ",(state>>i&1)+1);
		puts("");
		return;
	}
	puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;
	scanf("%d%d",&C,&T);
	while(T--){
		//puts("-----------------------------");
		scanf("%d%d",&n,&m);
		int axor=0,bxor=0;
		for(int i=1;i<=n;++i){
			scanf("%d",&a[i]);
			axor^=a[i];
		}
		for(int i=1;i<=m;++i){
			scanf("%d",&b[i]);
			bxor^=b[i];
		}
		if(axor!=bxor){
			puts("No");
			continue;
		}
		if(m==1){
			puts("Yes");
			for(int i=1;i<=n-m;++i)
				printf("1 ");
			puts("");
			continue;
		}
		if(n-m<=16)
			solve1();
		else{
			puts("Yes");
			for(int i=1;i<=n-m;++i)
				printf("1 ");
			puts("");
		}
	}
	return 0;
}