#include<iostream>
#include<vector>
using namespace std;
const int N=500;
int t,idx,n,m,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>idx>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(n==m){
			bool f=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					cout<<"No"<<'\n';
					f=0;
					break;
				}
			}
			if(f){
				cout<<"Yes"<<'\n'<<'\n';
			}
		}
		else if(m==1){
			long long ans=0;
			for(int i=1;i<=n;i++)ans=ans^a[i];
			if(ans==b[1]){
				cout<<"Yes"<<'\n';
				for(int i=1;i<=n-1;i++)cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No"<<'\n';
		}
		else{
			cout<<"No"<<'\n';
		}
	}
	return 0;
}
