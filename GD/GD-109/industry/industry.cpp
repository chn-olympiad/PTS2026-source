#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+5;
vector<int>e[N];
int p[N],lo[N],dep[N],fa[N][25],d[N],ans,n,m;
int v[N];
vector<int>g[N];
vector<int> add(vector<int>x,vector<int>y){
	vector<int>res=x;
	for(int k:y){
		res.push_back(k);
	}
	return res;
}
void dfs(int x,int f){
	dep[x]=dep[f]+1;
	fa[x][0]=f;
	for(int i=1;(1<<i)<dep[x];i++){
		fa[x][i]=fa[fa[x][i-1]][i-1];
	}
	for(int y:e[x]){
		if(y==f)continue;
		dfs(y,x);
	}
}
void js(int x,int f){
	d[x]=d[f]+1;
	g[x].push_back(x);
	for(int y:e[x]){
		if(y==f)continue;
		js(y,x);
		g[x]=add(g[x],g[y]);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	while(dep[x]>dep[y]){
		x=fa[x][lo[dep[x]-dep[y]]];
	}
	if(x==y){
		return x;
	}
	for(int i=20;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
bool cmp(int x,int y){
	return x>y;
}
bool lls(int x,int y){
	int len=min(g[x].size(),g[y].size());
	for(int i=0;i<len;i++){
		if(g[x][i]>g[y][i]){
			return 1;
		}else if(g[x][i]<g[y][i]){
			return 0;
		}
	}
	return g[x].size()>g[y].size();
}
void solve(int s,int t,int root,int oy,int r){
	for(int i=1;i<=n;i++){
		g[i].clear();
		v[i]=0;
	}
	js(root,0);
	for(int i=1;i<=n;i++){
		for(int j=0;j<g[i].size();j++){
			g[i][j]=d[g[i][j]]-d[i];
		}
		sort(g[i].begin(),g[i].end(),cmp);
	}
	sort(p+1,p+1+n,lls);
	if(oy==0){
		v[t]=1;
	}else{
		int x=s,y=t,d=lca(s,t);
		while(x!=d){
			v[x]=1;
			x=fa[x][0];
		}
		while(y!=d){
			v[y]=1;
			y=fa[y][0];
		}
		v[d]=1;
	}
	int f=0;
	for(int i=1;i<=n;i++){
		if(g[p[i]]!=g[p[f]]){
			f=i;
		}
		if(f>r)break;
		if(v[p[i]]){
			ans++;
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int id;
	cin>>id>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	for(int i=1;i<=n;i++){
		p[i]=i;
	}
	for(int i=2;i<=n;i++){
		lo[i]=lo[i/2]+1;
	}
	dfs(1,0);
	cin>>m;
	while(m--){
		ans=0;
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(r==1){
			if(ox==0&&oy==0){
				if(s==t)ans=1;
			}else if(ox&&oy){
				ans=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
			}else{
				ans=1;
			}
			cout<<ans<<"\n";
			continue;
		}
		if(ox==0){
			solve(s,t,s,oy,r);
			cout<<ans<<"\n";
		}else{
			int x=s,y=t,d=lca(s,t);
			while(x!=d){
				solve(s,t,x,oy,r);
				x=fa[x][0];
			}
			while(y!=d){
				solve(s,t,y,oy,r);
				y=fa[y][0];
			}
			solve(s,t,d,oy,r);
			cout<<ans<<"\n";
		}
	}
	return 0;
}
