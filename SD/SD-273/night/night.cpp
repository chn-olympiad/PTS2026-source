#include<bits/stdc++.h>
using namespace std;
const long long N=6000;
long long n,m,s,a[N],b[N],k,C,ans1,ans2,sum1,sum2,c[N],f[N],flag=0,ans[N];;
void dfs(long long x){
	if(flag){
		return ;
	}
	if(x==n-m){
		long long l=n+1,r=n*2;
		for(int i=n+1;i<=n*2;i++){
			f[i]=a[i-n];
		}
		for(int i=1;i<=n-m;i++){
			if(c[i]==1){
				f[++r]=f[l]^f[l+1];
				l+=2;
			}
			if(c[i]==2){
				f[--l]=f[r]^f[r-1];
				r-=2;
			}
		}
		for(int i=l;i<=r;i++){
			if(f[i]!=b[i-l+1]){
				return ;
			}
		}
		flag=1;
		for(int i=1;i<=n-m;i++){
			ans[i]=c[i];
		}
		return ;
	}
	c[x+1]=1;
	dfs(x+1);
	c[x+1]=2;
	dfs(x+1); 
	return ;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&C,&k);
	while(k--){
		flag=0;
		scanf("%lld%lld",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%lld",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%lld",&b[i]); 
		}
		dfs(0);
		if(flag){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("%lld ",ans[i]);
			}
			printf("\n");
		}
		else{
			printf("No\n");
		}
	}
	return 0;
}
