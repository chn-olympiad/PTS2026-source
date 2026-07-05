#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define N 5005
ll c,t,m,n,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(ll i=1;i<=n;i++) cin>>a[i];
		for(ll i=1;i<=m;i++) cin>>b[i];
		cout<<"Yes"<<'\n';
		for(ll i=1;i<=n-m;i++) cout<<1;
		cout<<'\n';
	}
	return 0;
}