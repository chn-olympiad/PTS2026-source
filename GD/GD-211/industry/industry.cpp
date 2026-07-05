#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>

const int N=114514;

using namespace std;

vector<int> vc[N];void lnk(int x,int y){vc[x].push_back(y);vc[y].push_back(x);}

int fa[N],dep[N],siz[N],son[N],top[N];

void dfs(int u,int l){
	fa[u]=l;for(int v:vc[u]) if(v!=l) dfs(v,u);
}

void dfs1(int u,int l){
	fa[u]=l;dep[u]=dep[l]+1;
	for(int v:vc[u]) if(v!=l){
		dfs1(v,u);siz[u]+=siz[v];
		if(siz[v]>siz[son[u]]) son[u]=v;
	}
}

void dfs2(int u,int t){
	top[u]=t;if(son[u]) dfs2(son[u],t);
	for(int v:vc[u]) if(!top[v]) dfs2(v,v);
}

int lca(int x,int y){
	while(top[x]!=top[y]) dep[top[x]]>dep[top[y]]?x=fa[top[x]]:y=fa[top[y]];
	return dep[x]<dep[y]?x:y;
}

struct qry{int s,t,ox,oy,r;}Q[N];

bool cmp(vector<int> x,vector<int> y){
	for(int i=0;i<min(x.size(),y.size());++i) if(x[i]>y[i]) return 1;
	return x.size()>y.size();
}

vector<int> a[N];

struct Cmp{
	bool operator()(int x,int y){return cmp(a[x],a[y]);}
};

priority_queue<int,vector<int>,Cmp> q;

bool d[N];int e[N],V[N],rk[114][514];

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n,m,s,t,ox,oy,r,flg=0;scanf("%d%d",&c,&n);
	if(c==2){
		for(int i=1,x,y;i<n;++i) scanf("%d%d",&x,&y),lnk(x,y);
		dfs1(1,0);dfs2(1,1);
		scanf("%d",&m);while(m--){
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(!ox&&!oy) printf("%d\n",s==t);
			else if(!ox||!oy) puts("1");
			else printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
		}
		return 0;
	}
	if(c==1){
		flg=1;int R=1;
		for(int i=1,x,y;i<n;++i){
			scanf("%d%d",&x,&y);if(d[x]) R=x;if(d[y]) R=y;
			d[x]=d[y]=1;
		}
		scanf("%d",&m);for(int i=1;i<=m;++i){
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(s!=R&&t!=R){
				if(s!=t) s=2,t=3;
				else s=t=2;
			}
			else s=s==R?1:2,t=t==R?1:2;
			Q[i]=(qry){s,t,ox,oy,r};
		}
		n=3;lnk(1,2);lnk(1,3);
	}
	if(!flg){
		for(int i=1,x,y;i<n;++i) scanf("%d%d",&x,&y),lnk(x,y);
		scanf("%d",&m);for(int i=1;i<=m;++i) scanf("%d%d%d%d%d",&Q[i].s,&Q[i].t,&Q[i].ox,&Q[i].oy,&Q[i].r);
	}
	for(int R=1;R<=n;++R){
		dfs(R,0);int l=0;for(int i=1;i<=n;++i) a[i].clear();
		for(int i=1;i<=n;++i) e[i]=vc[i].size()-(i!=R);
		for(int i=1;i<=n;++i) if(vc[i].size()==1&&i!=R) a[i].push_back(0),l=i,q.push(i);
		int cur=0;while(!q.empty()){
			int u=q.top();q.pop();a[u].push_back(V[u]=cur+=cmp(a[u],a[l]));
			if(fa[u]) for(int x:a[u]) a[fa[u]].push_back(x);
			a[u].clear();if(!--e[fa[u]]) q.push(fa[u]);
		}
		for(int i=1;i<=n;++i){
			rk[R][i]=1;for(int j=1;j<=n;++j) rk[R][i]+=V[j]>V[i];
		}
		//for(int i=1;i<=n;++i) printf("%d%c",rk[R][i]," \n"[i==n]);
	}
	dfs1(1,0);dfs2(1,1);
	for(int i=1;i<=m;++i){
		s=Q[i].s;t=Q[i].t;ox=Q[i].ox;oy=Q[i].oy;r=Q[i].r;
		int ac=lca(s,t),u,ans=0;vector<int> X,Y;
		if(ox){
			u=s;while(u!=ac) X.push_back(u),u=fa[u];
			u=t;while(u!=ac) X.push_back(u),u=fa[u];
			X.push_back(ac);
		}else X.push_back(s);
		if(oy){
			u=s;while(u!=ac) Y.push_back(u),u=fa[u];
			u=t;while(u!=ac) Y.push_back(u),u=fa[u];
			Y.push_back(ac);			
		}else Y.push_back(t);
		for(int x:X) for(int y:Y) ans+=rk[x][y]<=r;
		printf("%d\n",ans);
	}
}
/*
1
4
1 2
1 3
1 4
1
1 1 1 1 1
*/
