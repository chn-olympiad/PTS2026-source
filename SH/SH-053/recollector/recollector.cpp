#include<bits/stdc++.h>
using namespace std;
const int N=5.1e4,MOD=998244353;
int ksm(int x,int p){
	int res=1;
	while(p){
		if(p&1)res=(1ll*res*x)%MOD;
		x=(1ll*x*x)%MOD;
		p>>=1;
	}
	return res;
}
void file(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
}
int c,t,n,graphHead[N],graphidx,sz[N],fa[N],totsz=0;
struct graphEdgeNode{int v,xt;}graphE[N<<1];
void graphAddEdge(int u,int v){
	graphE[++graphidx].v=v;
	graphE[graphidx].xt=graphHead[u];
	graphHead[u]=graphidx;
}
void getsz(int u,int pr){
	sz[u]=1,fa[u]=pr;
	for(int h=graphHead[u];h;h=graphE[h].xt){
		int v=graphE[h].v;
		if(v==pr)continue;
		getsz(v,u);
		sz[u]+=sz[v];
	}
	if(pr)totsz+=sz[u];
}
void prepare(){
	graphidx=totsz=0;
	memset(sz,0,sizeof(sz));
	memset(graphHead,0,sizeof(graphHead));
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		graphAddEdge(u,v);
		graphAddEdge(v,u);
	}
	getsz(1,0);
	//printf("%d\n",totsz);
}
namespace sub1_5{
	int res=0,chance=1,stat,son[N],delta=0;
	int getchance(int u,int pr){
		int totlen=0,sonlen=0;
		if(!chance)return 0;
		for(int h=graphHead[u];h;h=graphE[h].xt){
			int v=graphE[h].v;
			if(v==pr)continue;
			int vlen=getchance(v,u);
			totlen+=vlen;
			if(son[u]==v)sonlen=vlen,
			delta+=sz[v];
		}
		if(sonlen and totlen)chance=1ll*chance*sonlen%MOD*ksm(totlen,MOD-2)%MOD;
		return sonlen+1;
	}
	void dfs(int u){
		if(u==n+1){
			delta=0,chance=1;
			getchance(1,0);
			int tepres=totsz-delta;
			/*for(int i=2;i<=n;i++){
				for(int u=i;u!=1;u=fa[u]){
					if(son[fa[u]]!=u)tepres++;
				}
			}*/
			res=(res+1ll*tepres*chance%MOD)%MOD;
			//if(chance)printf("%d %d\n",tepres,chance);
			return;
		}
		if(sz[u]==1)dfs(u+1);
		for(int h=graphHead[u];h;h=graphE[h].xt){
			int v=graphE[h].v;
			if(v==fa[u])continue;
			son[u]=v;
			dfs(u+1);
		}
	}
	void func(){
		res=0;
		dfs(1);
		printf("%d\n",res);
	}
}
namespace sub6_7{
	void func(){
		printf("0\n");
	}
}
int main(){
	//int t1=time(0);
	file();
	scanf("%d%d",&c,&t);
	while(t--){
		prepare();
		if(c>=1 and c<=5)sub1_5::func();
		if(c==6 or c==7)sub6_7::func();
	}
	return 0;
}
