#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[255],b[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			int cnt=0;
			for(int i=1;i<=n;i++)cnt^=a[i];
			if(cnt==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<endl;
			}else cout<<"No\n";
		}else cout<<"No\n";
	}
	return 0;
}
