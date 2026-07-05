#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=255;
int a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int id,t;
	cin>>id>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n==m){
			bool flag=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					flag=0;
				}
			}
			if(flag){
				cout<<"Yes\n";
				cout<<"\n";
			}else{
				cout<<"No\n";
			}
			continue;
		}
		cout<<"No\n";
	}
	return 0;
}
