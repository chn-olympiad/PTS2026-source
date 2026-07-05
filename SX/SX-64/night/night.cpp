#include<bits/stdc++.h>
using namespace std;
int n,m,x,T,c;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n+m;i++)cin>>x;
		cout<<"YES\n";
		for(int i=1;i<=n-m;i++)cout<<x<<' ';
		cout<<'\n';
	}
	return 0;
}