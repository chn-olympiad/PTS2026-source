#include<bits/stdc++.h>
using namespace std;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)cout<<1<<' ';
		cout<<endl;
	}
	return 0;
}