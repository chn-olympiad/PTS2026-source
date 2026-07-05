#include<bits/stdc++.h>
#define int long long
#define pr pair<int,int>
#define fi first
#define se second
#define endl '\n'
using namespace std;
const int N=100005;
int n,m,c;
vector<int>g[N];
struct Set{
	vector<Set>v;
	bool operator<(const Set&b)const{
		return v<b.v;
	}
	void output(){
		cout<<'(';
		for(auto i:v)i.output(),cout<<',';
		cout<<')';
	}
}v[N];
void dfs2(int x,int fa,int z,vector<Set>&vv){
	if(x!=z)vv.push_back(v[x]);
	for(auto i:g[x]){
		if(i==fa)continue;
		dfs2(i,x,z,vv);
	}
}
void dfs(int x,int fa){
	v[x]=Set();
	for(auto i:g[x]){
		if(i==fa)continue;
		dfs(i,x);
	}
	dfs2(x,fa,x,v[x].v);
	sort(v[x].v.begin(),v[x].v.end(),[](const Set&a,const Set&b){
		return b<a;
	});
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
#ifndef XYZ
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
#endif
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin>>m;
	while(m--){
		int a,b,c,d,e;
		cin>>a>>b>>c>>d>>e;
		dfs(a,0);
		int s=1;
		for(int i=1;i<=n;i++){
			if(v[b]<v[i])++s;
		}
		cout<<(s<=e)<<'\n';
	}
	return 0;
}

