#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
const int N=5e3+5,M=1<<15,mod=998244353;
vector<int>G[N];
int inv[N],Siz[N],sz[N],siz[N],f[N][N],g[N][N],ff[N][N],gg[N][N],tf[N][N],tg[N][N],rev[M],rt[M],A[M],B[M],C[M],D[M],lst;
int qpow(int x,int y=mod-2){int res=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)res=1ll*res*x%mod;return res;}
void init(){inv[1]=1;for(int i=2;i<N;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;}
inline void add(int &x,int y){x+=y;if(x>=mod)x-=mod;}
void pre(int n)
{
	if(n==lst)return;lst=n;
	for(int i=1;i<n;++i)rev[i]=rev[i>>1]>>1|(i&1?n>>1:0);
	rt[n/2]=1;
	for(int i=n/2+1,w=qpow(3,(mod-1)/n);i<n;++i)rt[i]=1ll*rt[i-1]*w%mod;
	for(int i=n/2-1;~i;--i)rt[i]=rt[i<<1];
}
void NTT(int *a,int n,int op)
{
	pre(n);
	if(op)reverse(a+1,a+n);
	for(int i=0;i<n;++i)if(rev[i]>i)swap(a[i],a[rev[i]]);
	for(int i=1;i<n;i<<=1)for(int j=0;j<n;j+=i<<1)for(int k=0,x,y;k<i;++k)
		x=a[j|k],y=1ll*rt[i|k]*a[j|k|i]%mod,a[j|k]=(x+y)%mod,a[j|k|i]=(x-y+mod)%mod;
	if(op)for(int i=0,inv=mod-(mod-1)/n;i<n;++i)a[i]=1ll*inv*a[i]%mod;
}
void dp(int u,int v)
{
	for(int j=0;j<=sz[u];++j)
	{
		int len=1<<__lg(siz[u]+sz[v])+1;
		for(int i=0;i<len;++i)A[i]=B[i]=C[i]=D[i]=0;
		for(int i=0;i<=siz[u];++i)A[i]=ff[i][j],B[i]=gg[i][j];
		for(int i=0;i<=sz[v];++i)C[i]=f[v][i],D[i]=g[v][i];
		NTT(A,len,0),NTT(B,len,0),NTT(C,len,0),NTT(D,len,0);
		for(int i=0;i<len;++i)D[i]=1ll*A[i]*D[i]%mod;
		for(int i=0;i<len;++i)A[i]=1ll*A[i]*C[i]%mod;
		for(int i=0;i<len;++i)B[i]=1ll*B[i]*C[i]%mod;
		NTT(A,len,1),NTT(B,len,1),NTT(D,len,1);
		for(int i=0;i<=siz[u]+sz[v];++i)
			add(tf[i][j],A[i]),add(tg[i][j],B[i]),add(tg[i][j],D[i]),add(tg[i][j],1ll*Siz[v]*A[i]%mod);
	}
	for(int i=0;i<=siz[u];++i)for(int k=0;k<=sz[v];++k)
	{
		add(tf[i+k][k],1ll*ff[i][0]*f[v][k]%mod);
		add(tg[i+k][k],1ll*gg[i][0]*f[v][k]%mod);
		add(tg[i+k][k],1ll*g[v][k]*ff[i][0]%mod);
	}
	sz[u]=max(sz[u],sz[v]),siz[u]+=sz[v],Siz[u]+=Siz[v];
	for(int i=0;i<=siz[u];++i)for(int j=0;j<=sz[u];++j)ff[i][j]=tf[i][j],gg[i][j]=tg[i][j],tf[i][j]=tg[i][j]=0;
}
void dfs(int u,int fa)
{
	if(fa)G[u].erase(find(G[u].begin(),G[u].end(),fa));
	if(!G[u].size()){f[u][1]=Siz[u]=sz[u]=1;return;}
	for(int v:G[u])dfs(v,u);
	ff[0][0]=1,sz[u]=siz[u]=Siz[u]=0;
	for(int v:G[u])dp(u,v);
	for(int i=0;i<=siz[u];++i)for(int j=0;j<=sz[u];++j)
	{
		add(f[u][j+1],1ll*inv[i]*j%mod*ff[i][j]%mod),add(g[u][j+1],1ll*inv[i]*j%mod*gg[i][j]%mod);
		ff[i][j]=gg[i][j]=0;
	}
	++sz[u],++Siz[u];
}
void ATRI()
{
	int n;cin>>n;
	for(int i=1;i<=n;++i)G[i].clear();
	for(int i=1,u,v;i<n;++i)cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
	for(int i=1;i<=n;++i)for(int j=0;j<=n;++j)f[i][j]=g[i][j]=0;
	dfs(1,0);
	int ans=0;
	for(int i=0;i<=sz[1];++i)add(ans,g[1][i]);
	cout<<ans<<"\n";
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	init();int c,t;cin>>c>>t;while(t--)ATRI();
	return 0;
}