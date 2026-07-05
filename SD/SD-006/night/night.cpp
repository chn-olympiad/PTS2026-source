#include<bits/stdc++.h>
using namespace std;
int id,T,n,m;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>id>>T;
	while(T--){
		if(id==3){
			cin>>n>>m;
			long long sum=0;
			for(int i=1;i<=n;i++){
				int x;
				cin>>x;
				sum^=x;
			}
			int x;
			cin>>x;
			if(sum==x){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1";
				cout<<'\n';
			}
			else cout<<"No\n";
		}
	}
}
