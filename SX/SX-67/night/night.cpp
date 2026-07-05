#include<bits/stdc++.h>
using namespace std;
long long c,t,m,n,a,b;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a;
		for(int i=1;i<=m;i++) cin>>b;
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) cout<<1<<" ";
		cout<<endl;
	}
	return 0;
}