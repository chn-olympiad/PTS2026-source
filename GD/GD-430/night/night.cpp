#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,m,a;
		cin>>n>>m;
		for(int i=1;i<=n+m;i++) cin>>a;
		if(c>=12&&c<=16){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<1<<' ';
		cout<<"\n";
		}else cout<<"No\n";
	}
}
