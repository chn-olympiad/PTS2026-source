#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t;
	cin>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		vector<int>a(n+1),b(m+1);
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int j=1;j<=m;j++){
			cin>>b[j];
		}
		int sum=0;
		for(int i=1;i<=n;i++){
			sum^=a[i];
		}
		if(m==1){
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++){
					cout<<"1 ";
				}
				cout<<"\n";
			}
			else cout<<"No\n";
		}
		else if(m==2){
			int f=0;
			if(b[1]^b[2]!=sum){
				cout<<"No\n";
				continue;
			} 
			for(int i=2;i<=n-1;i++){
				if(a[i]==b[2]){
					f=1;
					cout<<"Yes\n";
					for(int j=1;j<=n-2;j++){
						if(i<j-1)cout<<1<<" ";
						else cout<<2<<" ";
					}
					cout<<"\n";
					break;
				}
			}
			if(f)continue;
			for(int i=2;i<n;i++){
				if(a[i]==b[1]){
					f=1;
					cout<<"Yes\n";
					for(int j=1;j<=n-2;j++){
						if(i<n-j)cout<<2<" ";
						else cout<<1<<" ";
					}
					cout<<"\n";
					break;
				}
			}
			if(f)continue;
			cout<<"No\n"; 
		}
	}
	return 0;
}
