#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define mems(arr,x) memset(arr,x,sizeof(arr))
#define memc(arr1,arr2) memcpy(arr1,arr2,sizeof(arr2))
using namespace std;
bool mem1;
inline void gmn(int &x,int y){(x>y)&&(x=y);}
inline void gmx(int &x,int y){(x<y)&&(x=y);}
const int mod=998244353;
namespace FastMod{
	inline void madd(int &x,int y){x+=y;(x>=mod)&&(x-=mod);}
	inline void mdel(int &x,int y){x-=y;(x<0)&&(x+=mod);}
	inline void mmul(int &x,int y){x=1ull*x*y%mod;}
	inline int imadd(int x,int y){madd(x,y);return x;}
	inline int imdel(int x,int y){mdel(x,y);return x;}
	inline int immul(int x,int y){mmul(x,y);return x;}
	inline int qpow(int x,int y){int res=1;while(y){if(y&1)mmul(res,x);mmul(x,x);y>>=1;}return res;}
}
using namespace FastMod;
namespace OIMATT{
	const int maxn=5010;
	int n,ans;
	int f[maxn][maxn],g[maxn][maxn],h[maxn],p[maxn],siz[maxn],mxd[maxn],dep[maxn];
	int inv[maxn];
	namespace Graph{
		const int maxm=maxn<<1;
		#define go(x,i) for(int i=head[x],t=e[i].to;i;i=e[i].nxt,t=e[i].to)
		int cnt=1,head[maxn];
		struct edge{int nxt,to;}e[maxm];
		inline void add(int u,int v){e[++cnt]={head[u],v};head[u]=cnt;}
		inline void adde(int u,int v){add(u,v);add(v,u);}
		inline void rebuild(){cnt=1;for(int i=1;i<=n;i++)head[i]=0;}
	}
	using namespace Graph;
	void dfs(int u,int ft){
		mems(f[u],0);
		int sum=0,son=0;
		siz[u]=mxd[u]=1;
		go(u,_)if(t^ft){
			dfs(t,u);son++;
			if(siz[u]==1){
				for(int i=1;i<=mxd[t];i++)g[u][i]=f[t][i];
			}
			else{
				memcpy(h,g[u],sizeof(int)*(sum+5));
				memset(g[u],0,sizeof(int)*(sum+mxd[t]+5));
				for(int i=1;i<=sum;i++)for(int j=1;j<=mxd[t];j++)if(h[i]&&f[t][j])madd(g[u][i+j],immul(h[i],f[t][j]));
			}
			siz[u]+=siz[t];
			sum+=mxd[t];
			gmx(mxd[u],mxd[t]+1);
		}
		if(siz[u]==1)return f[u][1]=1,void();
		if(son==1){
			f[u][1]=0;
			go(u,_)if(t^ft)for(int i=1;i<=mxd[t];i++)f[u][i+1]=f[t][i];
			return;
		}
		go(u,_)if(t^ft){
			memcpy(p,g[u],sizeof(int)*(sum+5));
			int I=qpow(f[t][mxd[t]],mod-2);
			for(int i=sum-mxd[t];i;i--){
				h[i]=immul(p[i+mxd[t]],I);
				if(!h[i])	continue;
				for(int j=1;j<=mxd[t];j++)if(f[t][j])mdel(p[i+j],immul(h[i],f[t][j]));
			}
			for(int i=1;i<=sum-mxd[t];i++){
				if(!h[i])	continue;
				for(int j=1;j<=mxd[t];j++){
					if(!f[t][j])	continue;
					int p=1ull*h[i]*f[t][j]%mod*j%mod*inv[i+j]%mod;
					madd(ans,immul(p,siz[u]-siz[t]-1));
					madd(f[u][j+1],p);
				}
			}
		}
	}
	void matt(int _cases){
		ans=0;
		rebuild();
		scanf("%d",&n);
		for(int i=1;i<n;i++){int u,v;scanf("%d%d",&u,&v);adde(u,v);}
		for(int i=1;i<=n;i++)	inv[i]=qpow(i,mod-2);
		dfs(1,0);
		printf("%d\n",ans);
	}
}
bool mem2;
int main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	double sta=clock();
	debug("%.2fMB\n",abs(&mem1-&mem2)/1024./1024);
	int T=1;scanf("%*d%d",&T);for(int i=1;i<=T;i++)OIMATT::matt(i);
	debug("%.0fms\n",(clock()-sta)/CLOCKS_PER_SEC*1000);
}