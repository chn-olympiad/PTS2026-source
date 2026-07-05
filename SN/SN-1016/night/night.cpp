//SN-1016  西安铁一中学 王圣凯 
#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=255;
int n,m,a[N],b[N];
void sol(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1){
		int s=0;
		for(int i=1;i<=n;i++)s^=a[i];
		if(s==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++)cout<<"1 ";
			cout<<'\n';
		}else cout<<"No\n";
		return ;
	}
	
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);
	int c,t;cin>>c>>t;
	while(t--)sol();	
	return 0;
}

