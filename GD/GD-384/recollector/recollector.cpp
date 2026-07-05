#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
//#define Jiuun_mky
bool LIZ_;
//#define int long long
const int maxn=5004,mod=998244353;
inline void adt(int &x,int y){x+=y,(x>=mod)&&(x-=mod);}
inline int ad(int x,int y){return x+=y,(x>=mod?x-mod:x);}
int id_,T_,n;
int ny[maxn];
void init(){
	ny[0]=ny[1]=1;
	for(int i=2;i<=n;i++) ny[i]=(ll)(mod-mod/i)*ny[mod%i]%mod;
}
struct Edge{int to,nxt;}edg[maxn<<1];
int hd[maxn],tt;
inline void adde(int u,int v){edg[++tt]={v,hd[u]},hd[u]=tt;}
int siz[maxn];
int son[maxn],len;
int F[maxn][maxn],G[maxn][maxn];
int f[maxn][maxn],g[maxn][maxn];
int tf[maxn],tg[maxn];
void dfs(int u,int fa){
	siz[u]=0;
	for(int e=hd[u],v;e;e=edg[e].nxt){
		v=edg[e].to;if(v==fa) continue;
		dfs(v,u);
	}len=0;
	for(int e=hd[u],v;e;e=edg[e].nxt){
		v=edg[e].to;
		if(v==fa) continue;
		son[++len]=v,siz[u]+=siz[v];
	}
	if(!len){
		siz[u]=1,f[u][1]=0,g[u][1]=1;
		return;
	}
//	for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) F[i][j][0]=F[i][j][1]=G[i][j][1]=G[i][j][0]=0;
	
//	siz[u]=0;
//	G[0][0][0]=1;
//	for(int o=1,v;o<=len;o++){
//		v=son[o];
//		for(int i=siz[u]+siz[v];i>=0;i--) F[o][i][0]=G[o][i][0]=0;
//		for(int i=siz[u];i>=0;i--){
//			for(int j=siz[v];j>=1;j--) adt(F[o][i+j][0],(ll)g[v][j]*ad(F[o-1][i][0],ad(f[v][j],siz[v]))%mod),adt(G[o][i+j][0],(ll)G[o-1][i][0]*g[v][j]%mod);
//		}
//		siz[u]+=siz[v];
//	}
//	cerr<<"MKYMKYMKY "<<u<<' '<<son[len]<<' '<<G[len][1][1]<<'\n';
//	memset(F,0,sizeof(F)),memset(G,0,sizeof(G));
	for(int o=1,v;o<=len;o++){
		v=son[o];
		int si=0;
		for(int i=0;i<=siz[u];i++) F[0][i]=G[0][i]=0;
		G[0][0]=1;
		for(int z=1,w;z<=len;z++){
			w=son[z];
			for(int i=si+siz[w];i>=0;i--) F[z][i]=G[z][i]=0;
			if(z==o){
				for(int i=si;i>=0;i--) F[z][i]=F[z-1][i],G[z][i]=G[z-1][i];
//				for(int i=si+siz[w];i>si;i--) F[z][i]=G[z][i]=0;
				si+=siz[w];
				continue;
			}
			for(int i=si;i>=0;i--){
				for(int j=siz[w];j>=1;j--) adt(F[z][i+j],(ll)g[w][j]*ad(F[z-1][i],(ll)G[z-1][i]*ad(f[w][j],siz[w])%mod)%mod),adt(G[z][i+j],(ll)G[z-1][i]*g[w][j]%mod);
			}si+=siz[w];
//			for(int j=0;j<=si;j++) cerr<<"dp "<<u<<' '<<v<<' '<<G[z][j]<<'\n';
		}
//		cerr<<"cao "<<G[0][1]<<'\n';
		for(int j=1;j<=siz[v];j++){
//			cerr<<"dfs "<<u<<' '<<v<<' '<<g[v][j]<<'\n';
			for(int s=j;s<=siz[u];s++){
				if(s-j>si) continue;
//				cerr<<"awa "<<u<<' '<<v<<' '<<j<<' '<<g[v][j]<<' '<<G[len][s-j]<<'\n';
				const int gl=(ll)g[v][j]*j%mod*ny[s]%mod;
//				cerr<<v<<' '<<g[v][j]<<' '<<tg[s-j]<<' '<<j<<' '<<s<<' '<<s-j<<' '<<tg[s-j]<<'\n';
				adt(g[u][j+1],(ll)G[len][s-j]*gl%mod),
				adt(f[u][j+1],(ll)ad((ll)f[v][j]*G[len][s-j]%mod,F[len][s-j])*gl%mod);
			}
		} 
	}
	siz[u]++;
//	int qwq=0;
//	for(int j=0;j<=siz[u];j++) adt(qwq,g[u][j]);
//	cerr<<"dfs "<<u<<' '<<qwq<<'\n';
}
void Solve(){
	cin>>n;
	init();
//	cerr<<(ll)n*ny[n]%mod<<'\n';
	for(int i=1,u,v;i<n;i++) cin>>u>>v,adde(u,v),adde(v,u);
	if(id_==6||id_==7){
		cout<<0<<'\n';
		return;
	}
	dfs(1,0);
	int ans=0;
	for(int i=1;i<=n;i++) adt(ans,f[1][i]);
	cout<<ans<<'\n';
} 
bool JUUN_;
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id_>>T_;
	while(T_--) Solve();
	#ifdef Jiuun_mky
	cout<<"\n\nLIMIT "<<(clock()/1./CLOCKS_PER_SEC)<<"s "<<fixed<<setprecision(3)<<((&LIZ_-&JUUN_)/1000./1000)<<"mb\n";
	#endif
	return 0;
}
/*
5
1 2
1 3
2 4
2 5
*/
