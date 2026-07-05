#include <bits/stdc++.h>
using namespace std;
int ID;
int n,ca;
vector<int>e[100005];
namespace solve1{
	int rt;
	int res[3][3]={
		{1,2,2},
		{2,1,3},
		{2,3,1}
	};
	void solve(){
		for(int i=1;i<=n;i++) if(e[i].size()==n-1){rt=i;break;}
		cin>>ca;
		while(ca--){
			int u,v,ox,oy,r;
			cin>>u>>v>>ox>>oy>>r;
			if(u==v){cout<<"1\n";continue;}
			int lx,rx,ly,ry,ans=0;
			if(u==rt||v==rt){
				if(ox^oy) ans=(r>=2)+1;
				if(ox==0&&oy==0) ans=(r>=2);
				if(ox==1&&oy==1) ans=2*(r>=2)+2;
			}
			else{
				if(ox^oy) ans=(r>=2)+(r>=3)+1;
				if(ox==0&&oy==0) ans=(r>=3);
				if(ox==1&&oy==1) ans=4*(r>=2)+2*(r>=3)+3;
			}
			cout<<ans<<"\n";
		}
	}
}
namespace solve2{
	int de[100005],mi[100005][20],dfn[100005],num;
	int getmi(int u,int v){return dfn[u]<dfn[v]?u:v;}
	void dfs(int u,int fa){
		dfn[u]=++num,mi[dfn[u]][0]=fa,de[u]=de[fa]+1;
		for(auto v:e[u]) if(v!=fa) dfs(v,u);
		if(u==1) for(int j=1;j<20;j++) for(int i=1;i+(1<<j)-1<=n;i++) mi[i][j]=getmi(mi[i][j-1],mi[i+(1<<(j-1))][j-1]);
	}
	int LCA(int u,int v){
		if(u==v) return u;
		if((u=dfn[u])>(v=dfn[v])) swap(u,v);
		int t=__lg(v-u++);
		return getmi(mi[u][t],mi[v-(1<<t)+1][t]);
	}
	int dis(int u,int v){return de[u]+de[v]-2*de[LCA(u,v)]+1;}
	void solve(){
		dfs(1,0);
		cin>>ca;
		while(ca--){
			int u,v,ox,oy,r;
			cin>>u>>v>>ox>>oy>>r;
			if(u==v){cout<<"1\n";continue;}
			if(!ox&&!oy){cout<<"0\n";continue;}
			if(!ox||!oy) cout<<"1\n";
			else cout<<dis(u,v)<<"\n";
		}
	}
}
namespace solve3{
	int ch[15][15][15],fat[15];
	void dfs(int u,int fa){
		fat[u]=fa;
		for(auto v:e[u]) if(v!=fa) dfs(v,u);
	}
	int rt;
	int get(int u,int v){
		if(ch[rt][u][v]!=-2) return ch[rt][u][v];
		if(u==v) return ch[rt][u][v]=0;
		vector<int>p,q;
		for(auto w:e[u]) if(w!=fat[u]) p.emplace_back(w);
		for(auto w:e[v]) if(w!=fat[v]) q.emplace_back(w);
		sort(p.begin(),p.end(),[&](int u,int v){return get(u,v)==-1;});
		sort(q.begin(),q.end(),[&](int u,int v){return get(u,v)==-1;});
		int m=min(p.size(),q.size());
		for(int i=0;i<m;i++) if(get(p[i],q[i])) return ch[rt][u][v]=get(p[i],q[i]);
		if(p.size()>q.size()) return ch[rt][u][v]=-1;
		if(p.size()<q.size()) return ch[rt][u][v]=1;
		return ch[rt][u][v]=0;
	}
	void solve(){
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) for(int k=1;k<=n;k++) ch[i][j][k]=-2;
		for(int u=1;u<=n;u++){
			rt=u,dfs(u,0);
			for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) get(i,j);
		}
		cin>>ca;
		while(ca--){
			int u,v,ox,oy,r;
			cin>>u>>v>>ox>>oy>>r;
			int cnt=1;
			for(int i=1;i<=n;i++) cnt+=(ch[u][v][i]==1);
			cout<<(cnt<=r)<<"\n";
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>ID>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].emplace_back(v),e[v].emplace_back(u);
	}
	if(ID==1){solve1::solve();return 0;}
	if(ID==2){solve2::solve();return 0;}
	if(ID==5||ID==6){solve3::solve();return 0;}
	return 0;
}