#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
const int P=998244353;
ll Tid,T;
ll n,m;
ll a[300],b[300],d[1000],ans[300];

bool dfs(ll k,int c,ll l,ll r){
	if (k-1==n-m){
//		for (int i=485;i<=515;i++) printf("%lld ",d[i]);
//		puts("");
		for (int i=l;i<=r;i++){
			if (d[i]!=b[i-l+1]) return false;
		}
		return true;
	}
	bool flag=0;
	ans[k]=c;
//	for (int i=485;i<=515;i++) printf("%lld ",d[i]);
//	puts("");
	if (c==1){
		ll x=d[l],y=d[l+1];
		d[++r]=x^y;
		d[l]=0,d[++l]=0,++l;
		flag=dfs(k+1,1,l,r)||dfs(k+1,2,l,r);
		d[r]=0,--r;
		d[--l]=y,d[--l]=x;
	}
	else {
		ll x=d[r],y=d[r-1];
		d[--l]=x^y;
		d[r]=0,d[--r]=0,--r;
		flag=dfs(k+1,1,l,r)||dfs(k+1,2,l,r);
		d[l]=0,++l;
		d[++r]=y,d[++r]=x;
	}
	return flag;
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&Tid,&T);
	while (T--){
		scanf("%lld%lld",&n,&m);
		for (int i=1;i<=n;i++) scanf("%lld",&a[i]);
		for (int i=1;i<=m;i++) scanf("%lld",&b[i]);
		for (int i=501;i<=500+n;i++) d[i]=a[i-500];
		if (n>=m&&(dfs(1ll,1,(ll)501,(ll)500+n)||dfs(1ll,2,(ll)501,(ll)500+n))){
			puts("Yes");
			for (int i=1;i<n-m;i++) printf("%lld ",ans[i]);
			printf("%lld",ans[n-m]);
			putchar('\n');
		} 
		else puts("No");
	}
	return 0;
}
