#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
const int N=1e5+5;
int n,m,a[N],c[N],b[N],type,T;
void solve(){
	scanf("%d%d",&n,&m);
	int sa(0),sc(0);
	for(int i=1;i<=n;++i)
		scanf("%d",&a[i]),sa^=a[i];
	for(int i=1;i<=m;++i)
		scanf("%d",&b[i]),sc^=b[i];
	if(sa!=sc){
		puts("No");
		return;
	}
	if(m==1){
		puts("Yes");
		for(int i=1;i<n;++i)
			printf("1 ");
		puts("");
		return;
	}
	for(int s=0;s<(1<<(n-m));++s){
		for(int j=1;j<=n;++j)
			c[j+5000]=a[j];
		int l(5001),r(5000+n);
		for(int i=0;i<n-m;++i)
			if((s>>i)&1){
				c[l-1]=c[r]^c[r-1];
				--l,r-=2;
			}
			else{
				c[r+1]=c[l]^c[l+1];
				l+=2,r++;
			}
		bool flag(0);
		for(int i=l;i<=r;++i)
			if(c[i]!=b[i-l+1]){
				flag=1;
				break;
			}
		if(flag)continue;
		puts("Yes");
		for(int i=0;i<n-m;++i)
			if((s>>i)&1)printf("2 ");
			else printf("1 ");
		puts("");
		return;
	}
	puts("No");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&type,&T);
	while(T--)
		solve();
	return 0;
}

