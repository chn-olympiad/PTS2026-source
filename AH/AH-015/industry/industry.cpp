#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const int N=2e5+10,base=13331;
int tid,n,m,du[N],idx,dfn[N],st[19][N<<1],de[N],sz[N],out[N];
int tot,fi[N],ne[N<<1],to[N<<1];
ull pw[N];
void add(int x,int y){
	to[++tot]=y;ne[tot]=fi[x];fi[x]=tot;du[y]++;
}
int getdis(int x,int y){
	int l=dfn[x],r=dfn[y];
	if(l>r)swap(l,r);
	int k=__lg(r-l+1);
	return de[x]+de[y]-2*min(st[k][l],st[k][r-(1<<k)+1]);
}
void dfs(int u,int fa){
	dfn[u]=++idx;st[0][idx]=de[u];
	for(int i=fi[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa)continue;
		de[v]=de[u]+1;st[0][++idx]=de[u];
		dfs(v,u);
	}
	out[u]=idx;
}
namespace sub1{
	int rt;
	vector<int> getpath(int x,int y){
		if(x==y)return {x};
		if(x==rt)return {rt,y};
		if(y==rt)return {rt,x};
		return {x,y,rt};
	}
	void work(){
		for(int i=1;i<=n;i++)if(du[i]==n-1)rt=i;
		scanf("%d",&m);
		//rk[fa[rt]]=1,rk[rt]=2,rk[o]=3
		while(m--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			vector<int> vs,vt;
			if(!ox)vs.push_back(s);else vs=getpath(s,t);
			if(!oy)vt.push_back(t);else vt=getpath(s,t);
			int res=0;
			for(int s:vs)
				for(int t:vt)
					if(r>=3)res++;
						else if(s==rt)res+=(r==2||t==rt);
							else res+=(r==2&&t==rt||t==s);
			printf("%d\n",res);
		}
	}
}
namespace sub2{
	void work(){
		scanf("%d",&m);
		while(m--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(!ox&&!oy)printf("%d\n",s==t);
			else if(ox&&oy)printf("%d\n",getdis(s,t)+1);
			else puts("1");
		}
	}
}
vector<int> g[N];
vector<tuple<int,int,int>> gr[N];
bool f1[2010],f2[2][2010][2010],vis[2][2010][2010];int id[N],now,len[N],rk[N],ans[N];
ull hs[N];
ull shift(ull x){x^=x<<13;x^=x>>7;x^=x<<17;return x;}
void dfs1(int u,int fa){
	len[u]=0;f1[u]=0;g[u].clear();sz[u]=1;
	for(int i=fi[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa)continue;
		de[v]=de[u]+1;g[u].push_back(v);dfs1(v,u);len[u]=max(len[u],len[v]+1);
		sz[u]+=sz[v];
	}
}
void geths(int u){
	hs[u]=1llu*sz[u]*sz[u]*pw[len[u]];
	for(int v:g[u]){geths(v);hs[u]+=hs[v];}
}
bool cmp(int x,int y){
	if(hs[x]==hs[y])return 1;
	if(len[x]!=len[y])return len[x]>len[y];
	int o=dfn[x]<=dfn[y]&&dfn[y]<=out[x]||dfn[y]<=dfn[x]&&dfn[x]<=out[y];
	if(vis[o][x][y])return f2[o][x][y];
	vis[o][x][y]=vis[o][y][x]=1;
	if(!f1[x])sort(g[x].begin(),g[x].end(),cmp),f1[x]=1;
	if(!f1[y])sort(g[y].begin(),g[y].end(),cmp),f1[y]=1;
	for(int i=0;i<g[x].size()&&i<g[y].size();i++)
		if(hs[g[x][i]]!=hs[g[y][i]]){f2[o][x][y]=cmp(g[x][i],g[y][i]);f2[o][y][x]=!f2[o][x][y];return f2[o][x][y];}
	f2[o][x][y]=g[x].size()>g[y].size();f2[o][y][x]=!f2[o][x][y];
	return f2[o][x][y];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&tid,&n);
	for(int u,v,i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		add(u,v);add(v,u);
	}
	dfs(1,0);
	for(int j=1;(1<<j)<=idx;j++)
		for(int i=1;i+(1<<j)-1<=idx;i++)
			st[j][i]=min(st[j-1][i],st[j-1][i+(1<<j-1)]);
	if(tid==1){sub1::work();return 0;}
	if(tid==2){sub2::work();return 0;}
	pw[0]=1;
	for(int i=1;i<=n;i++)pw[i]=pw[i-1]*base;
	scanf("%d",&m);
	for(int s,t,ox,oy,r,i=1;i<=m;i++){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		gr[s].push_back({t,i,r});
	}
	for(int rt=1;rt<=n;rt++){
		de[rt]=0;dfs1(rt,0);now=rt;geths(rt);
		for(int i=1;i<=n;i++)id[i]=i;
		sort(id+1,id+n+1,cmp);
		for(int i=1;i<=n;i++)
			if(hs[id[i]]==hs[id[i-1]])rk[id[i]]=rk[id[i-1]];
				else rk[id[i]]=i;
		for(auto [t,i,r]:gr[rt])ans[i]=rk[t]<=r;
	}
	for(int i=1;i<=m;i++)printf("%d\n",ans[i]);
}
//So many adventures couldn't happen today
//So many songs we forgot to play
//So many dreams swing out of the blue
//We'll let them come true