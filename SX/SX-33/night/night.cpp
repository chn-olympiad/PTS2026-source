#include<bits/stdc++.h>
using namespace std;
int m,n,c,t,f;
long long a[255],b[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		f = 0;
		for(int i = 1;i<=n;i++)cin>>a[i];
		for(int i = 1;i<=m;i++)cin>>b[i];
		for(int i = 1;i<n;i++){
			a[i+1] = int(a[i]^a[i+1]);
		}
		for(int i = 1;i<m;i++){
			b[i+1] = int(b[i]^b[i+1]);
		}
		if(n-m==3){
			for(int i = 1;i<=m-2;i++){
				if(a[i]==b[1]&&a[i+1]==b[2])f = 1;
			}
			if(f){
				cout<<"Yes"<<"/n"<<"1 1 1"<<"/n";
				continue;
			}else cout<<"No"<<"/n",continue;
		}
		if(a[n]==b[m]){
			cout<<"Yes"<<endl;
			 for(int i = m;i<n;i++)cout<<1<<' ';
			cout<<endl;
		}else cout<<"No"<<endl;
	}
	return 0;
}
