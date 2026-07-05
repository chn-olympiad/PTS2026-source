#include<iostream>
#include<cstdio>
using namespace std;
const int N=255;
int id,T,n,m,a[N],b[N],c[3*N],l,r,op[N];
bool p;
void print(){
	printf("Yes\n");
	for(int i=1;i<=n-m;i++) printf("%d ",op[i]);
	printf("\n");
	return;
}
bool chck(){	
	for(int i=l,j=1;j<=m;i++,j++) if(c[i]!=b[j]) return 0;
	return 1;
}
void dfs(int x){
	if(p) return;
	if(x>n-m){
		if(chck()) print(),p=1;
		return;
	}
	int jl1=c[l],jl2=c[l+1];
	l+=2,c[++r]=jl1^jl2,op[x]=1,dfs(x+1);
	r--,c[--l]=jl2,c[--l]=jl1;
	if(p) return;
	jl1=c[r-1],jl2=c[r];
	r-=2,c[--l]=jl1^jl2,op[x]=2,dfs(x+1);
	l++,c[++r]=jl1,c[++r]=jl2;
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	scanf("%d%d",&id,&T);
	while(T--){
		p=0;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1]){
				printf("Yes\n");
				for(int i=1;i<n;i++) printf("1");
				printf("\n");
			}
			else printf("No\n");
			continue;
		}
		l=n+1,r=2*n;
		for(int i=l,j=1;i<=r;i++,j++) c[i]=a[j];
		dfs(1);
		if(!p) printf("No\n");
	}
	return 0;
}
