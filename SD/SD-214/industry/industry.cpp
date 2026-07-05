#include<bits/stdc++.h>
using namespace std;
int c,n,m;
namespace sub1{
	int rt,d[100010];
	inline int rk(int x,int y){
		if(x==rt){
			if(y==rt)return 1;
			return 2;
		}
		if(y==rt)return 2;
		if(y==x)return 1;
		return 3;
	}
	void solve(){
		for(int i=1,a,b;i<n;i++)cin>>a>>b,d[a]++,d[b]++;
		for(int i=1;i<=n;i++)if(d[i]==n-1)rt=i;
		cin>>m;
		while(m--){
			int s,t,ox,oy,r,res=0;
			cin>>s>>t>>ox>>oy>>r;
			vector<int>v={s};
			if(t!=s){
				v.emplace_back(t);
				if(s!=rt&&t!=rt)v.emplace_back(rt);
			}
			if(!ox&&!oy)res=(rk(s,t)<=r);
			else if(!ox)for(int y:v)res+=(rk(s,y)<=r);
			else if(!oy)for(int x:v)res+=(rk(x,t)<=r);
			else for(int x:v)for(int y:v)res+=(rk(x,y)<=r);
			cout<<res<<"\n";
		}
	}
}
namespace sub2{
	int dep[100010],f[100010][20];
	vector<int>g[100010];
	void dfs(int u,int fa){
		f[u][0]=fa;
		for(int i=1;i<20;i++)f[u][i]=f[f[u][i-1]][i-1];
		for(int j:g[u]){
			if(j==fa)continue;
			dep[j]=dep[u]+1,dfs(j,u);
		}
	} 
	inline int lca(int x,int y){
		if(dep[x]<dep[y])swap(x,y);
		for(int i=19;~i;i--)if(dep[f[x][i]]>=dep[y])x=f[x][i];
		if(x==y)return x;
		for(int i=19;~i;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
		return f[x][0];
	}
	inline int dis(int x,int y){
		return dep[x]+dep[y]-dep[lca(x,y)]*2;
	}
	void solve(){
		for(int i=1,a,b;i<n;i++)cin>>a>>b,g[a].emplace_back(b),g[b].emplace_back(a);
		dfs(1,0),cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if((ox+oy==1))cout<<1<<"\n";
			else if(ox+oy==0)cout<<(s==t)<<"\n";
			else cout<<dis(s,t)+1<<"\n";
		}
	}
}
namespace sub3{
	vector<int>g[2010],son[2010];
	int rk[2010][2010],id[2010],dep[2010],ok[2010];
	void dfs(int u,int fa){
		for(int j:g[u]){
			if(j==fa)continue;
			dep[j]=dep[u]+1,dfs(j,u),son[u].emplace_back(j);
		}
	}
	const int M=2050;
	unordered_map<int,int>mp;
	inline bool same(int x,int y){return(son[x]==son[y]);}
	bool cmp(int x,int y){
		if(x>y)return !cmp(y,x);
		int z=x*M+y;
		if(mp.find(z)!=mp.end())return mp[z];
		if(!ok[x])ok[x]=1,sort(son[x].begin(),son[x].end(),cmp);
		if(!ok[y])ok[y]=1,sort(son[y].begin(),son[y].end(),cmp);
		if(same(x,y))return x<y;
		for(int i=0;i<(int)min(son[x].size(),son[y].size());i++){
			if(same(son[x][i],son[y][i]))continue;
			return cmp(son[x][i],son[y][i]);
		}
		return(son[x].size()>son[y].size());
	}
	void solve(){
		for(int i=1,a,b;i<n;i++)cin>>a>>b,g[a].emplace_back(b),g[b].emplace_back(a);
		for(int rt=1;rt<=n;rt++){
			for(int i=1;i<=n;i++)son[i].clear();
			dfs(rt,0);
			for(int i=1;i<=n;i++)id[i]=i;
			memset(ok,0,sizeof(ok)),sort(id+1,id+1+n,cmp);
			for(int j=1,nw=0;j<=n;j++){
				if((j==1)||!same(id[j-1],id[j]))nw++;
				rk[rt][id[j]]=nw;
			}
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<(rk[s][t]<=r)<<"\n";
		}
	}
}
int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>c>>n;
    if(c==1)sub1::solve();
    else if(c==2)sub2::solve();
	else sub3::solve(); 
    return 0;
}
