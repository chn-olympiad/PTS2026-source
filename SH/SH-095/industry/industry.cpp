#include<algorithm>
#include<cstring>
#include<cstdio>
using namespace std;
using LL=long long;
const int N=100010,M=N+N,LOG=20;
int C,n,m,idx;	int h[N],e[M],ne[M];
inline void add(int a,int b){
	e[idx]=b;	ne[idx]=h[a];
	h[a]=idx++;	return;
}
int L[N],R[N],dep[N],fa[N][LOG];
inline void dfs(int u,int fa){
	static int ts=0;	L[u]=++ts;
	dep[u]=dep[::fa[u][0]=fa]+1;
	for(int i=1;i<LOG;i++)
		::fa[u][i]=::fa[::fa[u][i-1]][i-1];
	for(int i=h[u],v;~i;i=ne[i])
		if((v=e[i])!=fa)
			dfs(v,u);
	R[u]=ts;	return;
}
inline int LCA(int u,int v){
	if(dep[u]<dep[v]){
		int t=u;	u=v;	v=t;
	}
	for(int i=LOG-1;~i;i--)
		if(dep[fa[u][i]]>=dep[v])
			u=fa[u][i];
	if(u==v)
		return u;
	for(int i=LOG-1;~i;i--)
		if(fa[u][i]!=fa[v][i]){
			u=fa[u][i];	v=fa[v][i];
		}
	return fa[u][0];
}
inline int getdis(int u,int v){
	int dis=dep[u]+dep[v];
	dis-=2*dep[LCA(u,v)];
	return dis+1;
}
inline bool inpath(int u,int v,int k){
	bool uu=(L[k]<=L[u])&&(L[u]<=R[k]);
	bool vv=(L[k]<=L[v])&&(L[v]<=R[k]);
	return uu^vv;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&C);
	scanf("%d",&n);
	memset(h+1,-1,n<<2);
	int ctr1=0,ctr2=0;
	for(int i=1,a,b;i<n;i++){
		scanf("%d%d",&a,&b);
		add(a,b);	add(b,a);
		if(!ctr1){
			ctr1=a;	ctr2=b;
		}
		if((ctr1!=a)&&(ctr1!=b))
			ctr1=-1;
		if((ctr2!=a)&&(ctr2!=b))
			ctr2=-1;
	}
	int ctr=-1;
	if((~ctr1)||(~ctr2))
		ctr=(~ctr1)?ctr1:ctr2;
	dfs(1,0);
	scanf("%d",&m);
	for(int u,v,ou,ov,rk;m--;){
		scanf("%d%d",&u,&v);
		scanf("%d%d",&ou,&ov);
		scanf("%d",&rk);
		LL res=0;
		if(rk==1){
			if((!ou)&&(!ov))
				res=(u==v);
			else if(ou&&ov)
				res=getdis(u,v);
			else
				res=1;
			printf("%lld\n",res);
			continue;
		}
		int dis=getdis(u,v);
		if(~ctr){
			if((u==ctr)||(v==ctr))
				res=1ll*(ou?dis:1)*(ov?dis:1);
			else{
				if(rk==2){
					if((!ou)&&(!ov))
						res=(dis==1);
					else if(ou&&ov)
						res=dis+inpath(u,v,ctr)*2;
					else
						res=1+(getdis((ou?u:v),ctr)==2);
				}
				else
					res=(ou?dis:1)*(ov?dis:1);
			}
			printf("%lld\n",res);
			continue;
		}
		res=1ll*(ou?dis:1)*(ov?dis:1);
		printf("%lld\n",res);
	}
	return 0;
}