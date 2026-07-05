#include <iostream>
#include <vector>
#include <algorithm>
#define rep(a,b,c) for(int a=b;a<=c;a++)
using namespace std;
constexpr int N = 1e5+5;
int cc,n,m,a,b,c,d,ee,ans,siz[N];
vector<int> e[N];
vector<vector<int>> aa[N];
void dfs(int u,int f) {
	siz[u]=1;
	if(e[u].size()==1) aa[u]={{0}};
	for(auto v:e[u]) {
		if(v==f) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		vector<int> tmp;
		for(auto i:aa[v]) tmp.push_back(i.size());
		aa[u].push_back(tmp); tmp.clear();
		sort(aa[u].begin(),aa[u].end());
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>cc>>n;
	rep(i,1,n-1) cin>>a>>b,e[a].push_back(b),e[b].push_back(a);
	cin>>m;
    rep(i,1,m) {
        cin>>a>>b>>c>>d>>ee;
        rep(i,1,n) siz[i]=0,aa[i].clear();
        dfs(c,0);
        int rank=1;
        rep(i,1,n) rank+=(aa[i]>aa[d]);
        if(rank<=ee) cout<<"1\n";
        else cout<<"0\n";
	}
	return 0;
}