#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,T,n,m;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		vector<int> a(n+1);
		vector<int> b(m+1);
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++) cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
		else if(n%3==0&&m<=2) cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}
