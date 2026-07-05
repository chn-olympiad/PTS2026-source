#include<bits/stdc++.h>
using namespace std;
const int N=300;
int t,n,m,as,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>t>>t;
	while(t--){
		cin>>n>>m,as=0;
		for(int i=1;i<=n;i++)cin>>a[i],as^=a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(as==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++)cout<<"1 ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
	return 0;
}
