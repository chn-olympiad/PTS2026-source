#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5010,mod=998244353;
int tn;
int n;
vector<int>g[N];
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)g[i].clear();
	for(int i=1;i<=n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	puts("0");
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int _;
	cin>>tn>>_;
	while(_--)solve();
	return 0;
}
