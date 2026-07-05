#include<bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5;
int c,n,m;
vector<int>e[N];
basic_string<int>son[N];
string a[N];
inline void dfs(int u,int fa){
	son[u].clear();son[u]+=u;
	for(auto v:e[u])if(v!=fa)dfs(v,u),son[u]+=son[v];
	vector<string>c(0);
	for(auto v:son[u])if(v!=u)c.emplace_back(a[v]);
	sort(c.begin(),c.end());reverse(c.begin(),c.end());
	a[u]="1";
	for(auto x:c)a[u]+=x;a[u]+='0';
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1,u,v;i<n;++i)cin>>u>>v,e[u].emplace_back(v),e[v].emplace_back(u);
	cin>>m;
	for(int i=1;i<=m;++i){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		dfs(s,0);
		int cnt=1;
//		for(int i=1;i<=n;++i)cout<<i<<":"<<a[i]<<'\n';
		for(int i=1;i<=n;++i)cnt+=(a[t]<a[i]);
		cout<<(cnt<=r)<<'\n';
	}
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/
