#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,m,a[300],b[300],k1,k2;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i],k1=k1^a[i];
		for(int i=1;i<=m;i++)cin>>b[i],k2=k2^b[i];
		if(k1!=k2)cout<<"No"<<'\n';
		else{
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++)cout<<1<<" ";
			cout<<'\n';
		}
	}
	return 0;
}
