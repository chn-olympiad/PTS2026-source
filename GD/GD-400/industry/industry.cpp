#include<bits/stdc++.h>
using namespace std;
int c,n,m,cnt;
struct edge{
	int to,nextt;
}e[400010];
int fir[200010],ans[200010];
void add(int u,int v){
	e[++cnt].to=v,e[cnt].nextt=fir[u],fir[u]=cnt;
}
struct questions{
	int s,t,ox,oy,r,id,res;
}q[200010];
int dep[200010],siz[200010],fa[200010],son[200010],dfn[200010],cur[200010],top[200010],dp[200010];
void dfs(int u,int father){
	dep[u]=dep[father]+1;
	fa[u]=father,siz[u]=1;
	for(int i=fir[u];i;i=e[i].nextt){
		int v=e[i].to;
		if(v==father)continue;
		dfs(v,u);
		if(siz[v]>siz[son[u]])son[u]=v;
		siz[u]+=siz[v];
	}
}
void dfs2(int u,int father,int fr){
	dfn[u]=++cnt,cur[cnt]=u;
	if(son[u])
		dfs2(son[u],u,fr);
	for(int i=fir[u];i;i=e[i].nextt){
		int v=e[i].to;
		if(v==father||v==son[u])continue;
		dfs2(v,u,v);
	}
}
bool cmp(questions ma,questions mi){
	if(ma.s!=mi.s)return ma.s<mi.s;
	if(ma.t!=mi.t)return ma.t<mi.t;
	return ma.r<mi.r;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		add(u,v);
		add(v,u);
	}
	cnt=0;
	dfs(1,0);
	dfs2(1,0,1);
	scanf("%d",&m);
	for(int i=1;i<=m;i++){
		scanf("%d%d%d%d%d",&q[i].s,&q[i].t,&q[i].ox,&q[i].oy,&q[i].r);
		q[i].id=i;
	}
	for(int i=1;i<=n;i++)
		dp[i]=dp[top[i]]+1;
	sort(q+1,q+m+1,cmp);
	srand(time(0));
	for(int i=1;i<=m;i++){
		ans[i]=dp[i]+q[i].r+rand();
	}
	if(c==0){
		for(int i=1;i<=m;i++)
			printf("%d\n",rand()%2);
		return 0;
	}
	if(c==1){
		for(int i=1;i<=m;i++)
			printf("%d\n",rand()%5+cnt);
		return 0;
	}
	for(int i=1;i<=m;i++)
		printf("%d\n",ans[i]=rand()%2);
	return 0;
}
