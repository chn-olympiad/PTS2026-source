#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,T,n,m,a[10010],b;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			a[i]^=a[i-1];
		}
		cin>>b;
		if(a[n]==b){
			cout<<"Yes\n";
			for(int i=1;i<=n-1;i++){
				cout<<1<<" ";
			}
			cout<<"\n";
		}else{
			cout<<"No\n";
		}
	}
	return 0;
}
