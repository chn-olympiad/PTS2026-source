#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll id,T;
ll n,m;
ll a[1010],b[260];
bool f=false;
vector<ll> ans;
bool check(ll l,ll r){
	for(ll i=l;i<=r;i++){
		if(a[i]!=b[i-l+1]) return false;
	}
	return true;
}
void dfs(ll now,ll l,ll r){
	if(f) return;
	if(now>n-m){
		if(check(l,r)){
			printf("Yes\n"); 
			for(ll i=0;i<n-m;i++) printf("%lld ",ans[i]);
			printf("\n");
			f=true;
		}
		return;
	}
	ll x,y;
	x=a[l],y=a[l+1];
	a[r+1]=x^y;
	ans.push_back(1);
	dfs(now+1,l+2,r+1);
	ans.pop_back();
	a[l]=x,a[l+1]=y;
	x=a[r],y=a[r-1];
	a[l-1]=x^y;
	ans.push_back(2);
	dfs(now+1,l-1,r-2);
	ans.pop_back();
	a[r]=x,a[r-1]=y;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&id,&T);
	while(T--){
		scanf("%lld%lld",&n,&m);
		for(ll i=1;i<=n;i++) scanf("%lld",&a[i+n]);
		for(ll i=1;i<=m;i++) scanf("%lld",&b[i]);
		if(n<=16&&m<=16){//暴力8pts 
			f=false;
			ans.clear();
			dfs(1,1+n,n+n);
			if(!f) printf("No\n");			
		}
		else if(m==1){//只剩一个数 顺序无所谓 4pts 
			ll now=a[1+n];
			for(ll i=2;i<=n;i++) now^=a[i+n];
			if(now==b[1]){
				printf("Yes\n");
				for(ll i=1;i<n;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
		}
	}
	return 0;
} 
