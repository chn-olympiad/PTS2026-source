#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=300
int c,T,n,m,a[N],b[N];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(n==m){
			bool flag=true;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					flag=false;
					break;
				}
			}
			if(flag==true){
				cout<<"Yes\n\n";
			}else{
				cout<<"No\n";
			}
			continue;
		}
		if(m==1){
			int tmp=a[1];
			for(int i=2;i<=n;i++)tmp=tmp^a[i];
			if(tmp==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<n;i++){
					cout<<1<<' ';
				}
				cout<<'\n';
			}else{
				cout<<"No\n";
			}
			continue;
		}
		if(n>=3&&m>=3){
			if(a[1]==a[2]&&a[1]==a[3]&&a[1]==1){
				bool flag=true;
				for(int i=4;i<=n;i++){
					if(a[i]%2==1){
						flag=false;
						break;
					}
				}
				if(flag==true){
					if(b[1]==b[2]&&b[1]==b[3]&&b[1]==1){
						bool flag2=true;
						for(int i=4;i<=m;i++){
							if(b[i]%2==1){
								flag2=false;
								break;
							}
						}
						if(flag2==true){
							cout<<"No\n";
							continue;
						}
					}
				}
			}
		}
		cout<<"No\n";
	}
	return 0;
}
