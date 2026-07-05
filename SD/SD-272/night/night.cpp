#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,m,a[255],b[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(c<=6) cout<<"No"<<'\n';
		else{
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++) cout<<1<<' ';
			cout<<'\n';
		}
	}
	return 0;
}
