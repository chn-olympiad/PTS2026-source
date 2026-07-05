#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1010101;
ll op,t,m,n,k,a[N],b[N],c[N],tot,minn,ans[N];
void dfs(ll x,ll l,ll r){
	if(tot)return;
	if(r-l+1==m){
		ll p=0;
		for(int i=l;i<=r;i++){
			if(a[i]!=b[i-l+1]){
				p=1;
				break;
			}
		}
		if(!p){
			tot=1;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<c[i]<<" ";
			cout<<"\n";
		}
		return;
	}
	ll z=a[r+1];
	c[x+1]=1;
	a[r+1]=a[l]^a[l+1];
	dfs(x+1,l+2,r+1);
	a[r+1]=z;
	z=a[l-1],c[x+1]=2;
	a[l-1]=a[r]^a[r-1];
	dfs(x+1,l-1,r-2);
	a[l-1]=z,c[x+1]=0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>op>>t;
	while(t--){
		tot=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i+n];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			ll res=0;
			for(int i=1;i<=n;i++)res^=a[i+n];
			if(res==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<1<<" ";
				cout<<"\n";
			}else cout<<"No\n";
		}
		else{
			if(n<=20)dfs(0,n+1,2*n);
			if(!tot)cout<<"No\n";
		}
	}
	return 0;
} 
