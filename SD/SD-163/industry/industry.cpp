#include<bits/stdc++.h>
#define cmax(a,b) a=std::max(a,b) 
#define maxn 100005
#define pii std::pair<int,int>
#define pb push_back
#define fi first
#define se second
int C,n,q;
std::vector<int> to[maxn];
namespace Sub1{
	int dep[2005],mx[2005];
	std::vector<int> vec[maxn];
	void dfs1(int x,int fa){
		dep[x]=dep[fa]+1;
		for(int v:to[x]) if(v!=fa){
			dfs1(v,x),cmax(mx[x],mx[v]+1);
		}
	}
	int ans=0,MX;
	std::vector<int> back;
	void dfs2(int x,int fa,int t){
		if(mx[x]>MX) ans++;
		else if(mx[x]==MX) t=x,back.pb(x);
		else vec[t].pb(dep[x]-dep[t]);
		for(int v:to[x]) if(v!=fa) dfs2(v,x,t);
	} 
	void solve(){
		for(int i=1,x,y,o1,o2,r;i<=q;i++){
			scanf("%d%d%d%d%d",&x,&y,&o1,&o2,&r);
			dfs1(x,x),MX=mx[y],ans=1,dfs2(x,x,x);
			for(int p:back){
				std::sort(vec[p].begin(),vec[p].end(),
					std::greater<int>());
			}
			for(int p:back){
				if(p==y) continue;
				int l=std::min(vec[y].size(),vec[p].size());
				int flag=-1;
				for(int i=0;i<l;i++){
					if(vec[y][i]!=vec[p][i]){
						if(vec[y][i]>vec[p][i]) flag=1;
						else flag=0;
						break;
					}
				} 
				if(flag==-1){
					if(vec[p].size()>vec[y].size()) flag=1;
					else flag=0;
				}
				ans+=flag;
			}
			back.clear();
			for(int i=1;i<=n;i++) vec[i].clear();
			printf("%d\n",ans<=r);
		} 
	}
}
namespace Sub2{
	int rt=0;
	int rnk(int x,int y){
		if(x==rt) return y==x?1:2;
		else return y==x?1:(y==rt?2:3);
	}
	std::vector<int> get(int x,int y,int opt){
		std::vector<int> ret;
		if(opt==0) ret.pb(x);
		else{
			if(x==y) ret.pb(x);
			else{
				ret.pb(x),ret.pb(y);
				if(x!=rt&&y!=rt) ret.pb(rt);
			}
		}
		return ret;
	}
	void solve(){
		for(int i=1;i<=n;i++){
			if(to[i].size()==n-1) rt=i;
		}
		for(int i=1,x,y,o1,o2,r;i<=q;i++){
			scanf("%d%d%d%d%d",&x,&y,&o1,&o2,&r);
			int ans=0;
			for(int p1:get(x,y,o1)) for(int p2:get(y,x,o2)){
				ans+=rnk(p1,p2)<=r; 
			}
			printf("%d\n",ans);
		} 
	}
}
namespace Sub3{
	int fa[maxn],dep[maxn],siz[maxn],son[maxn];
	void dfs1(int x,int f){
		fa[x]=f,dep[x]=dep[f]+1,siz[x]=1;
		for(int v:to[x]) if(v!=f){
			dfs1(v,x),siz[x]+=siz[v];
			if(siz[v]>siz[son[x]]) son[x]=v;
		}
	}
	int top[maxn];
	void dfs2(int x,int t){
		top[x]=t;
		if(son[x]) dfs2(son[x],t);
		for(int v:to[x]) if(v!=fa[x]&&v!=son[x]){
			dfs2(v,v);
		}
	} 
	int lca(int x,int y){
		while(top[x]!=top[y]){
			if(dep[top[x]]>dep[top[y]]) x=fa[top[x]];
			else y=fa[top[y]];
		}
		return dep[x]<dep[y]?x:y;
	}
	void solve(){
		dfs1(1,1),dfs2(1,1);
		for(int i=1,x,y,o1,o2,r;i<=q;i++){
			scanf("%d%d%d%d%d",&x,&y,&o1,&o2,&r);
			if(o1+o2<2) printf("%d\n",(o1+o2==0)?(x==y):1);
			else{
				int l=lca(x,y);
				printf("%d\n",dep[x]+dep[y]-2*dep[l]+1);
			}
		} 
		
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&C,&n);
	for(int i=1,u,v;i<=n-1;i++){
		scanf("%d%d",&u,&v);
		to[u].pb(v),to[v].pb(u);
	}
	scanf("%d",&q);
	if(C==1) Sub2::solve();
	else if(C==2) Sub3::solve(); 
	else if(5<=C&&C<=8) Sub1::solve();
}
/*
luogu uid:566954
BanG Dream:It's MyGO!!!!!
*/

