#include<bits/stdc++.h>
typedef long long ll;
inline void rd(){}
template<typename T,typename ...U>
inline void rd(T &x,U &...args){
	T f=1;x=0;int ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=x*10+(ch-48),ch=getchar();
	x*=f;rd(args...);
}
const int N=5005,mod=998244353;
int n,c,T,sz[N],dep[N],md[N],inv[N];
int f[N][N],g[N],h[N],ans;
std::vector<int> e[N];
inline void Add(int &a,int b){(a+=b)>=mod?a-=mod:1;}
inline int KSM(int x,int n){
	int ans=1;
	while(n){
		if(n&1)ans=1ll*ans*x%mod;
		x=1ll*x*x%mod;n>>=1;
	}return ans;
}
void DFS(int x,int fa){
	sz[x]=dep[x]=1;md[x]=n+1;
	for(int y:e[x])if(y!=fa){
		DFS(y,x);
		sz[x]+=sz[y];
		dep[x]=std::max(dep[x],dep[y]+1);
		md[x]=std::min(md[x],md[y]+1);
	}
	for(int i=0;i<=dep[x];i++)f[x][i]=0;
	if(sz[x]==1){
		md[x]=1;
		f[x][1]=1;
		return ;
	}
	for(int i=1;i<=sz[x];i++)g[i]=0;
	g[0]=1;
	int R=0;
	for(int y:e[x])if(y!=fa){
		for(int i=0;i<=R+dep[y];i++)h[i]=0;
		for(int i=0;i<=R;i++)
			for(int j=1;j<=dep[y];j++){
				Add(h[i+j],1ll*g[i]*f[y][j]%mod);
			}
		R+=dep[y];
		for(int i=0;i<=R;i++)g[i]=h[i];
	}
	for(int y:e[x])if(y!=fa){
		int INV=KSM(f[y][md[y]],mod-2);
		for(int i=0;i<=R;i++)h[i]=g[i];
		for(int i=0;i<=R-dep[y];i++){
			h[i]=1ll*h[i+md[y]]*INV%mod;
			for(int j=md[y];j<=dep[y];j++){
				Add(h[i+j],mod-1ll*h[i]*f[y][j]%mod);
			}
		}
		for(int i=0;i<=R-dep[y];i++){
			for(int j=md[y];j<=dep[y];j++){
				Add(f[x][j+1],1ll*f[y][j]*h[i]%mod*inv[i+j]%mod*j%mod);
				Add(ans,1ll*f[y][j]*h[i]%mod*inv[i+j]%mod*i%mod*sz[y]%mod);
			}
		}
	}
}
inline void Solve(){
	rd(n);ans=0;
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1;i<n;i++){
		int x,y;rd(x,y);
		e[x].push_back(y);
		e[y].push_back(x);
	}
	for(int i=1;i<=n;i++)inv[i]=KSM(i,mod-2);
	DFS(1,0);
	printf("%d\n",ans);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	rd(c,T);
	while(T--)Solve();
	return 0;
}
