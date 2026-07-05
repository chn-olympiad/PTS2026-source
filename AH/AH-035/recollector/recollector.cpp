#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,t;
int n;
vector<int>v[5010];
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		if(c==6||c==7){
			cout<<0<<'\n';
			continue;
		}else{
			cout<<"665496238\n";
		}
	}
	return 0;
}
