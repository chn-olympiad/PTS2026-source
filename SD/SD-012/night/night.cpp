#include<bits/stdc++.h>
#define ll long long 
using namespace std;
const ll N=1010;
ll c,t,n,m,a[N],b[N],ans[N],w[N];
deque<ll>q;
bool check(){
	bool f=true;
	for(ll i=1;i<=m;i++){
		ll g=q.front();q.pop_front();
		if(g!=b[i])f=false;
		w[i]=g;
	}
	for(ll i=1;i<=m;i++){
		q.push_back(w[i]);
	}
	return f;
}
bool dfs(ll x){
	if(x==n-m+1){
		return check();
	}
	ll u=q.front();q.pop_front();
	ll v=q.front();q.pop_front();
	q.push_back(u^v);
	ans[x]=1;
	bool f=dfs(x+1);
	if(f==true)return true;
	q.pop_back();q.push_front(v);q.push_front(u);
	u=q.back();q.pop_back();
	v=q.back();q.pop_back();
	q.push_front(u^v);
	ans[x]=2;
	f=dfs(x+1);
	if(f==true)return true;
	q.pop_front();q.push_back(v);q.push_back(u);
	return false;
} 
void solve(){
	while(!q.empty())q.pop_back();
	scanf("%lld%lld",&n,&m);
	for(ll i=1;i<=n;i++){
		scanf("%lld",&a[i]);
		q.push_back(a[i]); 
	}
	for(ll i=1;i<=m;i++){
		scanf("%lld",&b[i]);
	}
	if(c<=2){
		bool f=dfs(1);
		if(f==false){
			printf("No\n");
			return;
		}
		printf("Yes\n");
		for(ll i=1;i<=n-m;i++){
			printf("%lld ",ans[i]);
		}
		printf("\n");
		return;
	}
	else if(c==3){
		ll now=a[1];
		for(ll i=2;i<=n;i++)now^=a[i];
		if(now==b[1]){
			printf("Yes\n");
			for(ll i=1;i<=n-m;i++)printf("1 ");
			printf("\n");
		}
		else printf("No\n");
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	while(t--)solve();
	return 0;
}
