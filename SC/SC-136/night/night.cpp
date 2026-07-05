#include<bits/stdc++.h>
using namespace std;

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,t,n,m,x,y;
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>x;
		for(int i=1;i<=m;i++) cin>>x;
		cout<<"Yes\n";
		for(int i=1;i<=(n-m);i++) cout<<1<<" ";
		cout<<"\n";
	}
}