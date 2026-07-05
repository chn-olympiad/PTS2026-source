#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll l,r;
ll a[3005];
ll n,m;
ll b[3005];
ll path[3005];//0-based
bool sub1dfs(ll dep){
	if(dep==m){
		for(ll i=1;i<=m;i++){
			if(a[i+l-1]!=b[i]) return 0;
		}	
		return 1;
	}
	path[n-dep]=1;
	ll old=l,ord=r;
	ll olv1,olv2;
	olv1=a[l];
	olv2=a[l+1];
	l+=2;
	a[r+1]=olv1^olv2;
	r++;
	if(sub1dfs(dep-1)) return 1;
	path[n-dep]=2;
	l=old;
	r=ord;
	a[l]=olv1;
	a[l+1]=olv2;
	olv1=a[r];
	olv2=a[r-1];
	r-=2;
	a[l-1]=olv1^olv2;
	l--;
	if(sub1dfs(dep-1)) return 1;
	l=old;
	r=ord;
	a[r]=olv1;
	a[r-1]=olv2;
	return 0;
}
void sub1(){
	cin>>n>>m;
	l=1000;
	r=1000+n-1;
	for(ll i=1;i<=n;i++){
		cin>>a[l+i-1];
	}
	for(ll i=1;i<=m;i++){
		cin>>b[i];
	}
	if(sub1dfs(n)){
		cout<<"Yes\n";
		for(ll i=0;i<n-m-1;i++){
			cout<<path[i]<<" ";
		}
		if(n-m>=1){
			cout<<path[n-m-1];
		}
		cout<<"\n";
	}
	else{
		cout<<"No\n";
	}
}
void sub2(){
	cin>>n>>m;
	ll xo=0;
	for(ll i=1;i<=n;i++){
		ll te;
		cin>>te;
		xo^=te;
	}
	ll tm;
	cin>>tm;
	if(xo==tm){
		cout<<"Yes\n";
		for(ll i=0;i<n-m-1;i++) cout<<1<<" ";
		if(n-m-1>=0) cout<<1;
		cout<<"\n";
	}
	else{
		cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll c,t;
	cin>>c>>t;
	if(c<=2){
		while(t--)sub1();
	}
	else{
		while(t--) sub2();
	}
	return 0;
}
