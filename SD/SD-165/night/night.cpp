#include<bits/stdc++.h>
using namespace std;
int a[255],b[255],s[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			s[i]=s[i-1]^a[i];
		}
		int sum=0;
		for(int i=1;i<=m;i++){
			cin>>b[i];
			sum^=b[i];
		}
		if(sum!=s[n]){
			cout<<"No\n";
			break;
		}
		if(m==1){
			int x=0;
			if(s[n]==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++)cout<<"1 ";
				cout<<"\n";
			}else{
				cout<<"No\n";
			}
			break;
		}
		bool f=0;
		for(int i=1;i<=n;i++){
			for(int j=i+2;j<=n;j++){
				int x=s[n]^s[i]^s[j-1];
				if(x==b[1]||x==b[2]){
					if(i!=1&&j!=n){
						cout<<"Yes\n";
						for(int i=1;i<=n-m;i++)cout<<"1 ";
						cout<<"\n";
						f=1;
						break;
					}
				}
			}
		}
		if(!f)cout<<"No\n";
	}
	return 0;
}


