#include <bits/stdc++.h>
using namespace std;

int c,n,m;
vector<int> g[2007];
vector<int> s[2007];
int ans[2007][2007];
int d[2007];
bool cmp(int x,int y){
	int siz=min(s[x].size(),s[y].size());
	for(int i=0;i<siz;i++){
		if(s[x][i]>s[y][i]) return 1;
		if(s[x][i]<s[y][i]) return 0;
	}
	return s[x].size()>s[y].size();
}
bool eq(int x,int y){
	int siz=min(s[x].size(),s[y].size());
	for(int i=0;i<siz;i++){
		if(s[x][i]!=s[y][i]) return 0;
	}
	return s[x].size()==s[y].size();
}
void dfs(int u,int fa){
	int cnt=0;
	for(int v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
	}
	for(int v:g[u]) if(v!=fa) d[++cnt]=v;
	if(cnt==0){
		s[u].push_back(1);
		//s[u].push_back(-1);
		s[u].push_back(0);
	}else{
		s[u].push_back(1);
		sort(d+1,d+cnt+1,cmp);
		for(int i=1;i<=cnt;i++){
			for(int x:s[d[i]]) s[u].push_back(x);
		}
		s[u].push_back(0);
	}
}
void work(int rt){
	for(int i=1;i<=n;i++) s[i].clear();
	dfs(rt,0);
	for(int i=1;i<=n;i++) d[i]=i;
	sort(d+1,d+n+1,cmp);
	for(int i=1;i<=n;i++){
		int u=d[i],v=d[i-1];
		if(v==0||!eq(u,v)) ans[rt][u]=i;
		else ans[rt][u]=ans[rt][v];
	}
}
signed main(){
	freopen("industry.in" ,"r",stdin );
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for(int i=1;i<=n;i++) work(i);
	cin>>m;
	for(int i=1,s,t,ox,oy,r;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(ox==1||oy==1){
			cout<<0<<endl;
			continue;
		}
		cout<<(ans[s][t]<=r)<<endl;
	}
}
