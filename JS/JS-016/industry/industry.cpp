#include<stdio.h>
#include<vector>
#include<algorithm>
#include<map>
#include<string.h>
#define M 100005
using namespace std;
int C,n,m;
vector<int> G[M];
int fa[M],dep[M],sz[M],big[M],top[M];
void dfs(int x){
	sz[x]=1,dep[x]=dep[fa[x]]+1;
	for(int y:G[x]) if(y!=fa[x]){
		fa[y]=x,dfs(y),sz[x]+=sz[y];
		if(sz[y]>sz[big[x]]) big[x]=y;
	}
}
void ctp(int x,int tp){
	top[x]=tp;
	if(big[x]) ctp(big[x],tp);
	for(int y:G[x]) if(y!=fa[x]&&y!=big[x])	ctp(y,y);
}
inline int LCA(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[x]]>dep[top[y]]) x=fa[top[x]];
		else y=fa[top[y]];
	}
	return dep[x]<dep[y]?x:y;
}
namespace F1{
int rt;
inline int que(int x,int y){
	if(x==rt){
		return y==rt?1:2;
	}else{
		if(y==x) return 1;
		else if(y==rt) return 2;
		else return 3;
	}
}
inline void solve(){
	for(int i=1;i<=n;++i) if(G[i].size()==n-1){rt=i;break;}
	scanf("%d",&m);
	while(m--){
		int x,y,u,v,r;scanf("%d%d%d%d%d",&x,&y,&u,&v,&r);
		vector<int> vc{x,y};
		if(x!=rt&&y!=rt&&x!=y) vc.push_back(rt);
		sort(vc.begin(),vc.end()),vc.erase(unique(vc.begin(),vc.end()),vc.end());
		vector<int> v1,v2;
		if(u) v1=vc;
		else v1={x};
		if(v) v2=vc;
		else v2={y};
		int ans=0;
		for(int p:v1) for(int q:v2) ans+=que(p,q)<=r;
		printf("%d\n",ans);
	}
}
};
namespace F2{
inline void solve(){
	scanf("%d",&m);
	while(m--){
		int x,y,u,v,r;scanf("%d%d%d%d%d",&x,&y,&u,&v,&r);
		if(!u&&!v){
			printf("%d\n",x==y);
		}else if(u&&v){
			printf("%d\n",dep[x]+dep[y]-2*dep[LCA(x,y)]+1);
		}else{
			puts("1");
		}
	}
}
};
namespace BF{
map<pair<int,int>,int> id;
bool vis[4005];
vector<int> vr[4005],vc[4005];
char F[4005][4005];
int a[2005][2005];
inline char cmp(int x,int y){
	if(~F[x][y]) return F[x][y];
	if(~F[y][x]) return F[x][y]=2-F[y][x];
	int a=vc[x].size(),b=vc[y].size();
	for(int i=0;i<min(a,b);++i){
		char c=cmp(vc[x][i],vc[y][i]);
		if(c==0) return F[x][y]=0;
		if(c==2) return F[x][y]=2;
	}
	if(a==b) return F[x][y]=1;
	if(a<b) return F[x][y]=0;
	return F[x][y]=2;
}
int tf[M];
void dfs(int x,int fa){
	tf[x]=fa;
	if(fa&&G[x].size()==1){
		vc[id[{x,fa}]]={};
		return;
	}
	if(fa&&vis[id[{x,fa}]]) return;
	vector<int> v,nv;
	for(int y:G[x]) if(y!=fa){
		dfs(y,x);
		vector<int> &u=vc[id[{y,x}]];
		nv.clear();
		int j=-1;
		for(int i=0;i<v.size();++i){
			while(j<(int)u.size()){
				int t=j<0?id[{y,x}]:u[j];
				if(cmp(t,v[i])) nv.push_back(t),++j;
				else break;
			}
			nv.push_back(v[i]);
		}
		while(j<(int)u.size()) nv.push_back(j<0?id[{y,x}]:u[j]),++j;
		v.swap(nv);
	}
	if(fa) vis[id[{x,fa}]]=1,vc[id[{x,fa}]].swap(v);
	else vr[x].swap(v);
}
int E[M];
inline void solve(){
	memset(F,-1,sizeof F);
	int tot=0;
	for(int i=1;i<=n;++i){
		if(fa[i]) E[id[{i,fa[i]}]=++tot]=i,E[id[{fa[i],i}]=++tot]=fa[i];
	}
	for(int i=1;i<=n;++i){
		dfs(i,0);
		a[i][i]=1;
		int cur=1,lc=1;
		int ls=0;
		for(int j:vr[i]){
			++lc;
			if(!ls||cmp(ls,j)>1) cur=lc,ls=j;
			a[i][E[j]]=cur;
		}
	}
	scanf("%d",&m);
	while(m--){
		int x,y,u,v,r;scanf("%d%d%d%d%d",&x,&y,&u,&v,&r);
		printf("%d\n",a[x][y]<=r);
	}
}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&C,&n);
	for(int i=1,u,v;i<n;++i)
		scanf("%d%d",&u,&v),G[u].push_back(v),G[v].push_back(u);
	dfs(1),ctp(1,1);
	if(C==1) return F1::solve(),0;
	else if(C==2) return F2::solve(),0;
	else if(5<=C&&C<=8) BF::solve();
}