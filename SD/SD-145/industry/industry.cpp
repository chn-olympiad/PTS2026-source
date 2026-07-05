#include<bits/stdc++.h>
using namespace std;
const int N = 1e5+5,sN = 2005;
int n,m,C,hd[N],ect = 2,rk[sN][sN],deg[N],dis[N],dv[N];
int dep[N],dfn[N],dct,st[20][N],bs[20] = {1},lgx[N],fa[N];
vector<int> dt[N],re[sN];
struct E{
	int v,nt;
}e[2*N];
void add(int u,int v){
	e[ect] = E{v,hd[u]};
	hd[u] = ect++;
}
void dfs0(int p,int fa){
	dis[p] = deg[p] = 0;
	for(int i = hd[p];i;i = e[i].nt){
		if(e[i].v==fa)continue;
		deg[p]++;
		dfs0(e[i].v,p);
		dis[p] = max(dis[p],dis[e[i].v]+1);
	}
	dt[dis[p]].emplace_back(p);
}
bool cmp(int u,int v){
	if(dis[u]<=1)return deg[u]>deg[v];
	for(int i = 0,ie = min(deg[u],deg[v]);i<ie;i++){
		if(re[u][i]!=re[v][i])
			return re[u][i]<re[v][i];
	}
	return deg[u]>deg[v];
}
inline int mdv(int u,int v){
	return dep[u]<dep[v]?u:v;
} 
inline int lca(int u,int v){
	if(u==v)return u;
	if(dfn[u]>dfn[v])swap(u,v);
	int x = lgx[dfn[v]-dfn[u]];
	return mdv(st[x][dfn[u]+1],st[x][dfn[v]-bs[x]+1]);
}
vector<int> su,sv;
void gst(int u,int v,int ou,int ov){
	if(!ou)su = {u};
	else su = {};
	if(!ov)sv = {v};
	else sv = {};
	int l = lca(u,v);
	while(v!=l){
		if(ou)su.emplace_back(v);
		if(ov)sv.emplace_back(v);
		v = fa[v];
	}
	v = u;
	while(1){
		if(ou)su.emplace_back(v);
		if(ov)sv.emplace_back(v);
		if(v==l)break;
		v = fa[v];
	}
}
void solve1(){
	for(int i = 1;i<=n;i++){
		for(int j = 0;j<n;j++)dt[j].clear();
		dfs0(i,0);
		for(int j = n-1;j;j--)dv[j-1] = dv[j]+(int)dt[j].size();
		for(int j = 0,r;j<n;j++){
			if(dt[j].empty())continue;
			for(int p:dt[j]){
				re[p].clear();
				for(int k = hd[p];k;k = e[k].nt)
					if(dis[e[k].v]<dis[p])
						re[p].emplace_back(rk[i][e[k].v]);
				sort(re[p].begin(),re[p].end());
			}
			sort(dt[j].begin(),dt[j].end(),cmp);
			r = 0;
			for(int k = 0,ke = (int)dt[j].size();k<ke;k++){
				if(k&&cmp(dt[j][k-1],dt[j][k]))r = k;
				rk[i][dt[j][k]] = r+dv[j];
			}
		} 
//		for(int j = 1;j<=n;j++)cerr << rk[i][j] << " \n"[j==n];
	}
	int u,v,ou,ov,r;
	for(int i = 1;i<=m;i++){
		scanf("%d%d%d%d%d",&u,&v,&ou,&ov,&r);
		gst(u,v,ou,ov);
		int ans = 0;
		for(int a:su)
			for(int b:sv)
				ans+=(rk[a][b]<r);
		printf("%d\n",ans);
	}
}
void dfs1(int p){
	dfn[p] = ++dct;
	st[0][dct] = fa[p];
	for(int i = hd[p];i;i = e[i].nt){
		if(e[i].v==fa[p])continue;
		fa[e[i].v] = p;
		dep[e[i].v] = dep[p]+1;
		dfs1(e[i].v);
	}
}
void solve2(){
	int u,v,ou,ov,r;
	for(int i = 1;i<=m;i++){
		scanf("%d%d%d%d%d",&u,&v,&ou,&ov,&r);
		if(!ou&&!ov)printf("%d\n",(u==v));
		else if(ou&&ov)printf("%d\n",dep[u]+dep[v]-2*dep[lca(u,v)]+1);
		else printf("1\n");
	}
}
void solve0(){
	int s = 0;
	for(int i = 1;i<=n;i++)
		if(e[hd[i]].nt)s = i;
	int u,v,ou,ov,r;
	for(int i = 1;i<=m;i++){
		scanf("%d%d%d%d%d",&u,&v,&ou,&ov,&r);
		gst(u,v,ou,ov);
		int ans = 0;
		for(int a:su)
			for(int b:sv){
				if(a==b)ans++;
				else{
					if(a==s||b==s)ans+=(r>=2);
					else ans+=(r>=3);
				}
			}
		printf("%d\n",ans);
	}
		
} 
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&C,&n);
	for(int i = 1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		add(u,v);add(v,u);
	}
	scanf("%d",&m);
	dfs1(1);
	for(int i = 1;i<20;i++)bs[i] = bs[i-1]<<1;
	for(int i = 1,k = 0;i<=n;i++)lgx[i] = (bs[k+1]<=i)?++k:k;
	for(int p = 1;bs[p]<=n;p++)
		for(int i = 1;i+bs[p]-1<=n;i++)
			st[p][i] = mdv(st[p-1][i],st[p-1][i+bs[p-1]]);
	if(C==2){
		solve2();
	}else{
		if(C==1&&n>=4)solve0();
		else if(n<=2000)solve1();
	}
	return 0;
}
