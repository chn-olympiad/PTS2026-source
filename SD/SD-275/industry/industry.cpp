#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int vis[N];
int n,root;
vector<int> edge[N];
int siz[N];
int son[N];
int cont(int x,int y){
	if(x==root&&y==root){
		return 0;
	}
	else if(x!=root&&y==root){
		return 1;
	}
	else if(x==root&&y!=root){
		return 1;
	}
	else if(x==y){
		return 0;
	}
	else{
		return 2;
	}
}
vector<int> g,z;
void solve1(){
	cin>>n;
	root=1;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		vis[x]++;
		vis[y]++;
		if(vis[x]==n-1){
			root=x;
		}
		if(vis[y]==n-1){
			root=y;
		}
	}
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		g.push_back(s);
		if(ox){
			g.push_back(t);
			if(s!=root&&t!=root){
				g.push_back(root);
			}
		}
		z.push_back(t);
		if(oy){
			z.push_back(s);
			if(s!=root&&t!=root){
				z.push_back(root);
			}
		}
		int ans=0;
		for(int i=0;i<g.size();i++){
			for(int j=0;j<z.size();j++){
				int x=g[i],y=z[j];
				if(cont(x,y)+1<=r){
					ans++;
				}       
			}
		}
		g.clear();
		z.clear();
		cout<<ans<<'\n';
	}
}
int dep[N];
int fa[N][25];
void dfs(int x){
	siz[x]=1;
	for(int i=0;i<edge[x].size();i++){
		int y=edge[x][i];
		if(y==fa[x][0]){
			continue;
		}
		fa[y][0]=x;
		dep[y]=dep[x]+1;
		dfs(y);
		siz[x]+=siz[y];
		son[x]=max(son[y]+1,son[x]);
	}
}
void init(){
	for(int i=1;i<=23;i++){
		for(int j=1;j<=n;j++){
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
}
int lca(int a,int b){
	if(dep[b]>dep[a]){
		swap(a,b);
	}
	int l=(dep[a]-dep[b]);
	for(int i=0;i<=23;i++){
		if((l>>i)&1){
			a=fa[a][i];
		}
	}
	if(a==b){
		return a;
	}
	for(int i=23;i>=0;i--){
		if(fa[a][i]!=fa[b][i]){
			a=fa[a][i];
			b=fa[b][i];
		}
	}
	return fa[a][0];
}
void solve2(){
	cin>>n;
	int x,y;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		edge[x].push_back(y);
		edge[y].push_back(x);
	}
	dfs(1);
	init();
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(!ox&&!oy){
			if(s==t){
				cout<<1<<'\n';
			}
			else{
				cout<<0<<'\n';
			}
			continue;
		}
		else if(ox&&oy){
			int k=lca(s,t);
			cout<<dep[s]+dep[t]-(dep[k]*2)+1<<'\n';
		}
		else{
			cout<<1<<'\n';
		}
	}
}
void solve3(){
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		edge[x].push_back(y);
		edge[y].push_back(x);
	}
	dfs(1);
	init();
	int m;
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int f=0,maxx=0;
		for(int i=0;i<edge[s].size();i++){
			int kkk=edge[s][i];
			int sum=siz[kkk],cnt=dep[kkk];
			if(sum>maxx||(kkk==t&&sum==maxx)){
				maxx=sum;
				f=kkk;
			}
		}
		if(f!=t){
			cout<<0<<'\n';
		}
		else{
			cout<<1<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	if(c==1){
		solve1();
		return 0;
	}
	else if(c==2){
		solve2();
		return 0; 
	}
	solve3();
	return 0;
} 
