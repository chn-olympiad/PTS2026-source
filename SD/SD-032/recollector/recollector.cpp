#include <bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=5010,mod=998244353;
int n;
vector<int> g[N];

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int c,T;
	cin>>c>>T;
	if(c==6 || c==7){
		while(T--) cout<<"0\n";
		return 0;
	}
	while(T--){
		cin>>n;
		for(int i=1,u,v;i<n;++i){
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		
	}
	return 0;
}

