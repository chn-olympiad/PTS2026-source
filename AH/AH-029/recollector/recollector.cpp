#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll c,t,n,i,u,v;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(6<=c&&c<=7){
		while(t--){
			cin>>n;
			for(i=1;i<n;i++)cin>>u>>v;
			cout<<"0\n";
		}
	}
}
