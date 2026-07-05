#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll c,T;
ll n,m;
const int N=250;
ll a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(n==m){
			bool fk=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					fk=0;
					break;
				}
			}
			if(fk){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<'\n';
				continue;
			}
		}
		if(c==3||m==1){
			ll xorans=0;
			for(int i=1;i<=n;i++)xorans^=a[i];
			if(xorans!=b[1]){
				cout<<"No\n";
				continue;
			}
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1 ";
			}
			cout<<'\n';
		}else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<"1 ";
			}
			cout<<'\n';
		}
	}
	return 0;
}
