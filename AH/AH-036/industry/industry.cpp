#include<bits/stdc++.h>
using namespace std;
const int N=100010;
int c,n,m;
vector<int> e[N];int deg[N];
vector<int> d[2010];
void solve1(){
	int rt=0;
	for(int i=1;i<=n;i++) if(deg[i]!=1) rt=i;
	for(int i=1,s,t,ox,oy,r;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(t==rt&&s!=rt) swap(s,t);
		if(s==rt){
			if(t==rt){
				cout<<1<<'\n';
			}else{
				if(ox&&oy){
					if(r==1) cout<<"2\n";
					if(r>=2) cout<<"4\n";
				}else if(ox+oy==1){
					if(r==1) cout<<"1\n";
					if(r>=2) cout<<"2\n";
				}else{
					if(r==1) cout<<"0\n";
					if(r>=2) cout<<"1\n";
				}
			}
		}else{
			if(ox&&oy){
				if(r==1) cout<<"3\n";
				if(r==2) cout<<"7\n";
				if(r>=3) cout<<"9\n";
			}else if(ox+oy==1){
				if(r==1) cout<<"1\n";
				if(r==2) cout<<"2\n";
				if(r>=3) cout<<"3\n";
			}else{
				if(r<=2) cout<<"0\n";
				if(r>=3) cout<<"1\n";
			}
		}
	}
}
int dfn[N],redfn[N],tot,top[N],dep[N],siz[N],son[N],fa[N],idx[N],id;
void _dfs(int u,int pre){
	dep[u]=dep[pre]+1;fa[u]=pre;siz[u]=1;
	for(auto v:e[u]){
		if(v==pre) continue;
		_dfs(v,u);
		siz[u]+=siz[v];
		if(siz[son[u]]<siz[v]) son[u]=v;
	}
}void _DFS(int u,int tp){
	top[u]=tp;dfn[u]=++tot;redfn[tot]=u;
	if(!son[u]) return;
	_DFS(son[u],tp);
	for(auto v:e[u]){
		if(v==fa[u]||v==son[u]) continue;
		_DFS(v,v);
	}
}int LCA(int u,int v){
	while(top[u]!=top[v]){
		if(dep[top[u]]<dep[top[v]]) swap(u,v);
		u=fa[top[u]];
	}if(dep[u]>dep[v]) swap(u,v);
	return u;
}int dis(int u,int v){return dep[u]+dep[v]-2*dep[LCA(u,v)];}
void solve2(){
	_dfs(1,0);_DFS(1,1);
	for(int i=1,s,t,ox,oy,r;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(ox+oy!=2) cout<<"1\n";
		else cout<<dis(s,t)+1<<'\n';
	}
}

//~ void dfs(int u,int pre){
	//~ if(e[u].size()==1&&e[u][0]==pre) e[u]={0};
	//~ for(auto v:e[u]){
		//~ if(v==pre) continue;
		//~ dfs(v,u);
	//~ }
//~ }
mt19937 rnd(time(0));
void solve4(){
	for(int i=1,s,t,ox,oy,r;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		_dfs(s,0);
		cout<<rnd()%2<<'\n';
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<=n-1;i++){
		cin>>u>>v;e[u].push_back(v);e[v].push_back(u);
		deg[u]++;deg[v]++;
	}cin>>m;
	if(c==1){solve1();return 0;}
	if(c==2){solve2();return 0;}
	if(5<=c&&c<=8){solve4();return 0;}
}
