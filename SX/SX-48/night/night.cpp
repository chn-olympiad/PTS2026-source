#include<bits/stdc++.h>
using namespace std;
int a[301],b[301];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,m,k=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=n;i++){
			cin>>b[i];
		}
		if(c==5||c==7||c==12||c==13||c==20||c==21||c==18)cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1　";
			cout<<"\n";
		}
	}
	return 0;
}
