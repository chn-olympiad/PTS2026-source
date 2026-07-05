#include <iostream>
#include <cstdio>
using namespace std;
int c,t,n,m,a[1001],b[251],o[251];
void work1() {
	int x=0;
	for(int i=1;i<=n;++i) x^=a[i];
	if(x==b[1]) {
		puts("Yes");
		for(int i=1;i<n;++i) printf("1 ");
		puts("");
	}
	else puts("No");
}
void dfs(int d,int l,int r) {
	if(d>n-m) {
		bool fl=true;
		for(int i=l;i<=r;++i) fl&=(a[i]==b[i-l+1]);
		if(fl) {
			o[0]=1;
			puts("Yes");
			for(int i=1;i<=n-m;++i) printf("%d ",o[i]);
			puts("");
		}
		return;
	}
	o[d]=1;
	int x=a[l],y=a[l+1];
	a[r+1]=x^y;
	dfs(d+1,l+2,r+1);
	if(o[0]) return;
	a[l]=x,a[l+1]=y;
	o[d]=2;
	x=a[r-1],y=a[r];
	a[l-1]=x^y;
	dfs(d+1,l-1,r-2);
	if(o[0]) return;
	a[r-1]=x,a[r]=y;
}
void work2() {
	for(int i=1;i<=n;++i) a[i+250]=a[i];
	o[0]=0;
	dfs(1,251,n+250);
	if(!o[0]) puts("No");
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--) {
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;++i) scanf("%d",&a[i]);
		for(int i=1;i<=m;++i) scanf("%d",&b[i]);
		if(m==1) work1();
		else work2(); 
	}
	return 0;
}
