#include <bits/stdc++.h>
#define N 100010
using namespace std;
int c,T,tot;
vector<int> edge[N];
int dfn[N],dep[N],fa[N],siz[N],top[N],son[N];
string val[N];vector<string> ans[N];
struct node{
	string s;
	int id;
	bool operator<(const node&a) const{
		return s>a.s;
	}
}w[N];
void dfs1(int u,int pa){
	fa[u]=pa;
	int maxson=-1;
	dep[u]=dep[pa]+1;
	siz[u]=1;
	for(auto v:edge[u]){
		if(v==pa) continue;
		dfs1(v,u);
		siz[u]+=siz[v];
		if(siz[v]>maxson){
			maxson=siz[v];
			son[u]=1;
		}
	}
}
void dfs2(int u,int topf){
	top[u]=topf;
	dfn[u]=++tot;
	if(son[u]==0) return;
	dfs2(son[u],topf);
	for(auto v:edge[u]){
		if(v==fa[u]||v==son[u]) continue;
		dfs2(v,v);
	}
}
int lca(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[y]]>dep[top[y]]) swap(x,y);
		y=fa[top[y]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	return y;
}
bool cmp(string a,string b){
	return a>b;
}
int dfs(int u,int pa){
	int son=0;
	int mx=0;
	for(auto v:edge[u]){
		if(v==pa) continue;
		mx=max(dfs(v,u),mx);
		son++;
		for(auto s:ans[v]){
			ans[u].push_back(s);
		}
	}
	mx++;
	char c=mx+'0';
	string s=s+c;
	sort(ans[u].begin(),ans[u].end(),cmp);
	for(auto t:ans[u]){
		s=s+t;
	}
	//cout<<s<<'\n';
	w[u].id=u,w[u].s=s;
	ans[u].push_back(s);
	if(son==0){
		ans[u].push_back("1");
		w[u].id=u;
		w[u].s="1";
		return 1;
	} 
	return mx;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
		cin>>c;
		int n;
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
		int T;
		cin>>T;
		dfs1(1,0);
		dfs2(1,1);
		while(T--){
			for(int i=1;i<=n;i++) val[i]="\0",ans[i].clear();
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(c==5||c==6||c==7||c==8){
				dfs(s,0);
				sort(w+1,w+1+n);
				bool f=0;
				for(int i=1;i<=r;i++){
					//cout<<w[i].s<<'\n';
					if(w[i].id==t){
						f=1;
					}
				}
				if(f) cout<<1<<'\n';
				else cout<<0<<'\n';
			}
			else if(c==2){
				if(ox==0&&oy==0){
					if(s==t) cout<<1<<'\n';
					else cout<<0<<'\n';
				}
				else if(ox==0&&oy==1){
					cout<<1<<'\n';
				}
				else if(ox==1&&oy==0){
					cout<<1<<'\n';
				}
				else{
					int z=lca(s,t);
					int len=dep[s]+dep[t]-2*dep[z]+1;
					cout<<len;
				}
			}
		}
	return 0;
}
