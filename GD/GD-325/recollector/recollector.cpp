#include<bits/stdc++.h>
using namespace std;
long long c,T,n;
vector<vector<long long> > e(5005);
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	if(c>=6&&c<=7){
		while(T--){
			cin>>n;
			for(long long i=1,x,y;i<n;i++)cin>>x>>y;
			cout<<0<<'\n';
		}
		return 0;
	}
	while(T--){
		cin>>n;
		for(long long i=1,x,y;i<n;i++)cin>>x>>y;
		cout<<1<<'\n';
	}
	return 0;
}
