#include<bits/stdc++.h>
using namespace std;
const int N=1010;
int c,T,a[N],b[N],n,m;
int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m>1){
			cout<<"No\n";
			continue;
		}
		int s=0;
		for(int i=1;i<=n;i++)s^=a[i];
		if(s!=b[1]){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<n;i++)cout<<"1 ";
		cout<<"\n";
	}
	return 0;
}
