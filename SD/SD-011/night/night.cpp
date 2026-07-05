#include<bits/stdc++.h>
#define ll long long
const ll N=2010;
using namespace std;
ll C,T,n,m;
ll a[N],b[N],c[N];
bool dfs(ll cnt,ll l,ll r){
	if(cnt==n-m+1){
		for(ll i=l;i<=r;i++){
			if(a[i]!=b[i-l+1])return false;
		}
		return true;
	}
	c[cnt]=1;
	ll z=a[r+1];
	a[r+1]=a[l]^a[l+1];
	if(dfs(cnt+1,l+2,r+1)){
		a[r+1]=z;
		return true;
	}
	a[r+1]=z;
	c[cnt]=2;
	z=a[l-1];
	a[l-1]=a[r]^a[r-1];
	if(dfs(cnt+1,l-1,r-2)){
		a[l-1]=z;
		return true;
	}
	a[l-1]=z;
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	while(T--){
		scanf("%lld%lld",&n,&m);
		for(ll i=1;i<=n;i++)scanf("%lld",&a[i]);
		for(ll i=1;i<=m;i++)scanf("%lld",&b[i]);
		if(m==1){
			ll res=0;
			for(ll i=1;i<=n;i++)res^=a[i];
			if(res==b[1]){
				printf("Yes\n");
				for(ll i=1;i<=n-m;i++){
					printf("1 ");
				}
				printf("\n");
			}
			else printf("No\n");
			continue;
		}
		for(ll i=1;i<=n;i++)a[i+500]=a[i];
		if(dfs(1,1+500,n+500)){
			printf("Yes\n");
			for(ll i=1;i<=n-m;i++){
				printf("%lld ",c[i]);
			}
			printf("\n");
		}
		else printf("No\n");
	}
	return 0;
}
