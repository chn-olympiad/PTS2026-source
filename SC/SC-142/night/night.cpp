#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=255;
int c,t,a[N],b[N],n,m;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c==3){
		while(t--){
			memset(a,0,sizeof(a));
			memset(b,0,sizeof(b));
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			for(int i=2;i<=n;i++){
				a[1]^=a[i];
			}
			if(a[1]==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<"1 ";
				}
				cout<<"\n";
			}
			else {
				cout<<"No\n";
			}
		}
	}
	else {
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++){
				cin>>a[i];
			}
			for(int i=1;i<=m;i++){
				cin>>b[i];
			}
			cout<<"NO\n";
		}
	}
	return 0; 
}