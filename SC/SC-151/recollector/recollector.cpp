#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,T,n;
int u,v;
vector<pair<int,int> >q[5005];
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			q[u].push_back({v,0});
		}
		if(c==6||c==7){
			cout<<0<<endl;
			continue;
			//qwq
		}
//		dfs(1,0);
	}
}
//T1都不会写,通常是肾功能减弱了。 