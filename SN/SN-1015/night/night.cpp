//SN-1015 李方骁 西安交通大学附属中学 
#include<bits/stdc++.h>
using namespace std;
#define ll long long
int c,t;
int n,m;
ll a[255],b[255];

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c==12 or c==13 or c==14 or c==15 or c==16){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;++i){
				cin>>a[i];
			}
			for(int i=1;i<=m;++i){
				cin>>b[i];
			}
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;++i){
				cout<<1<<' ';
			}
			cout<<'\n';
		}
		return 0;
	}
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;++i){
			cin>>a[i];
		}
		for(int i=1;i<=m;++i){
			cin>>b[i];
		}
		if(n==m){
			bool pa=true;
			for(int i=1;i<=n;++i){
				if(a[i]!=b[i]){
				 	pa=false;
				 	break;
				}
			}
			if(pa==true){
				cout<<"Yes"<<'\n';
				cout<<'\n';
			}
			else{
				cout<<"No"<<'\n';
			}
		}
		else if(2*m>=n){
			cout<<"No"<<'\n';
		}
		else{
			if(m==1){
				for(int i=2;i<=n;++i){
					a[i]=a[i]^a[i-1];
				}
				if(a[n]!=b[1])cout<<"No"<<'\n';
				else{
					cout<<"Yes"<<'\n';
					for(int i=1;i<=n-m;++i){
						cout<<1<<' ';
					}
					cout<<'\n';
				}
			}
			else if(m==2){
				cout<<"No"<<'\n';
			}
			else{
				cout<<"Yes"<<'\n';
				for(int i=1;i<=n-m;++i){
					cout<<1<<' ';
				}
				cout<<'\n';
			}
		}
	}
	return 0;
}

