// SN-0010 夏菁阳 西安高新第一中学 
#include<bits/stdc++.h>
#define il inline
using namespace std;

constexpr int MAXN=1e5+5;
int c,n,m,head[MAXN],tot;
struct{
	int v,to;
}e[MAXN<<1];
il void addedge(int u,int v){
	e[++tot]={v,head[u]};
	head[u]=tot;
}

namespace sa{
	int deg[MAXN],rt;
	il int main(){
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			deg[u]++,deg[v]++;
		}
		for(int i=1;i<=n;i++)
			if(deg[i]==n-1){
				rt=i;
				break;
			}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			auto chk=[r](int s,int t)->int{
				if(s==rt){
					if(t==rt) return 1;
					else return r>=2;
				}else{
					if(t==s) return 1;
					else if(t==rt) return r>=2;
					else return r>=3;
				}
			};
			if(!ox&&!oy) cout<<chk(s,t)<<'\n';
			else if(!ox&&oy){
				if(s!=rt&&t!=rt) cout<<chk(s,s)+chk(s,rt)+chk(s,t)<<'\n';
				else if(s==rt&&t==rt) cout<<chk(s,rt)<<'\n';
				else if(s==rt) cout<<chk(s,rt)+chk(s,t)<<'\n';
				else cout<<chk(s,rt)+chk(s,s)<<'\n';
			}else if(ox&&!oy){
				if(s!=rt&&t!=rt) cout<<chk(s,t)+chk(rt,t)+chk(t,t)<<'\n';
				else if(s==rt&&t==rt) cout<<chk(rt,t)<<'\n';
				else if(s==rt) cout<<chk(rt,t)+chk(t,t)<<'\n';
				else cout<<chk(rt,t)+chk(s,t)<<'\n';
			}else{
				vector<int>sht{s,rt,t};
				sort(sht.begin(),sht.end());
				sht.erase(unique(sht.begin(),sht.end()),sht.end());
				int ans=0;
				for(auto x:sht)
					for(auto y:sht)
						ans+=chk(x,y);
				cout<<ans<<'\n';
			}
		}
		return 0;
	}
}
namespace sb{
	int fa[MAXN],dep[MAXN],siz[MAXN],son[MAXN],top[MAXN];
	il void dfs(int u,int fno){
		dep[u]=dep[fa[u]=fno]+1;
		siz[u]=1;
		for(int i=head[u],v;i;i=e[i].to){
			if((v=e[i].v)==fno) continue;
			dfs(v,u);
			siz[u]+=siz[v];
			if(siz[son[u]]<siz[v]) son[u]=v;
		}
	}
	il void dfs2(int u,int t){
		top[u]=t;
		if(!son[u]) return;
		dfs2(son[u],t);
		for(int i=head[u],v;i;i=e[i].to)
			if(!top[v=e[i].v]&&son[u]!=v)
				dfs2(v,v);
	}
	il int lca(int x,int y){
		while(top[x]!=top[y]){
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			x=fa[top[x]];
		}
		return dep[x]<dep[y]?x:y;
	}
	il int dis(int x,int y){
		return dep[x]+dep[y]-2*dep[lca(x,y)];
	}
	il int main(){
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			addedge(u,v),addedge(v,u);
		}
		dfs(1,0),dfs2(1,1);
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(!ox&&!oy) cout<<(s==t)<<'\n';
			else if(ox&&oy) cout<<dis(s,t)+1<<'\n';
			else cout<<"1\n";
		}
		return 0;
	}
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(0);
	cin>>c>>n;
	if(c==1) return sa::main();
	if(c==2) return sb::main();
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		addedge(u,v),addedge(v,u);
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<(s==t)<<'\n';
	}
	return 0;
}

