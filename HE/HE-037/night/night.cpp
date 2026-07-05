#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[255],b[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		int ax=0,bx=0;
		for(int i=1;i<=n;i++) cin>>a[i],ax^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],bx^=b[i];
		if(ax==bx){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<' ';
			cout<<'\n';
		}
		else cout<<"No\n";
	}
}
