#include<bits/stdc++.h>
using namespace std;bool Mbe;
typedef long long ll;
const int P=998244353;
struct mit{
	int x;mit(){}mit(int x):x(x){}
	operator int()const{return x;}
	mit operator+(int y)const{y+=x;return y<P?y:y-P;}
	mit operator-(int y)const{y=x-y;return y<0?y+P:y;}
	mit operator*(int y)const{return(ll)x*y%P;}
	void operator+=(int y){x+=y;x>=P&&(x-=P);}
	void operator-=(int y){x-=y;x+=x>>31&P;}
	void operator*=(int y){x=(ll)x*y%P;}
};
const int N=5005;
mit I[N];
struct Init{Init(){
	I[1]=1;for(int i=2;i<N;i++)I[i]=I[P%i]*(P-P/i);
}}Initer;
namespace MAOJUN{

int n;
const int E=N<<1;
int tt,hd[N],to[E],ns[E];
inline void Add(int u,int v){to[++tt]=v;ns[tt]=hd[u];hd[u]=tt;}

int sn[N],s[N],ln[N];
mit as,p[N][N],f[N],g[N],pr[N][N],sf[N][N];int pz[N],sz[N];
vector<int>G[N];
void df1(int u,int f){
	s[u]=1;sn[u]=0;G[u].clear();
	for(int e=hd[u];e;e=ns[e]){
		int v=to[e];if(v==f)continue;
		G[u].emplace_back(v);
		df1(v,u);s[u]+=s[v];ln[v]>ln[sn[u]]&&(sn[u]=v);
	}
	ln[u]=ln[sn[u]]+1;
}
mt19937 rnd(350297);
void df2(int u){
	if(!sn[u]){p[u][1]=1;return;}
	for(int v:G[u])df2(v);
	shuffle(G[u].begin(),G[u].end(),rnd);
	int d=G[u].size();
	for(int i=1;i<=ln[u];i++)p[u][i]=0;
	int z=0;f[0]=1;
	for(int i=0;i<d;i++){
		int v=G[u][i];
		pz[i]=z;memcpy(pr[i],f,z+1<<2);
		if(i==d-1)break;
		for(int y=1;y<=ln[v];y++)if(p[v][y])for(int x=0;x<=z;x++)
			g[x+y]+=f[x]*p[v][y];
		z+=ln[v];
		for(int i=0;i<=z;i++){f[i]=g[i];g[i]=0;}
	}
	z=0;f[0]=1;
	for(int i=d-1;~i;i--){
		int v=G[u][i];
		sz[i]=z;memcpy(sf[i],f,z+1<<2);
		if(i==0)break;
		for(int y=1;y<=ln[v];y++)if(p[v][y])for(int x=0;x<=z;x++)
			g[x+y]+=f[x]*p[v][y];
		z+=ln[v];
		for(int i=0;i<=z;i++){f[i]=g[i];g[i]=0;}
	}
	for(int i=0;i<d;i++){
		int v=G[u][i];
		memset(f,0,sizeof f);
		for(int x=0;x<=pz[i];x++)if(pr[i][x])
			for(int y=0;y<=sz[i];y++)if(sf[i][y])
				f[x+y]+=pr[i][x]*sf[i][y];
		z=pz[i]+sz[i];
		for(int i=1;i<=ln[v];i++)if(p[v][i]){
			mit w=0;
			for(int x=0;x<=z;x++)w+=f[x]*I[x+i];
			w*=p[v][i]*i;
			as+=w*(s[u]-1-s[v]);p[u][i+1]+=w;
		}
	}
}
inline void slv(){
	tt=0;memset(hd,0,sizeof hd);
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){scanf("%d%d",&u,&v);Add(u,v);Add(v,u);}
	df1(1,0);as=0;df2(1);
	printf("%d\n",as);
}
inline void main(){int T;scanf("%*d%d",&T);while(T--)slv();}

}bool Med;int main(){
#ifdef IO
	freopen("A-big.in","r",stdin);
	// freopen("A/recollector1.in","r",stdin);
	freopen(".out","w",stdout);
#endif
#ifdef TM
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#else
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
#endif
	MAOJUN::main();
	return 0;
}