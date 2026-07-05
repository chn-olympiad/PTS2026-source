#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5009;
const int mod=998244353;
int c,T,n,iv[2*N],ans;
int tot,h[N],to[2*N],ne[2*N];
void add(int u,int v){
	tot++;to[tot]=v;ne[tot]=h[u];h[u]=tot;
}
int ksm(int a,int b){
	int ans=1,x=a;
	for(;b;b>>=1){
		if(b&1) ans=ans*x%mod;
		x=x*x%mod;
	}
	return ans;
}
int siz[N],d[N],ad[N],f[N][N],g[N][N],tmp[N][N],vl[N][N];
void dfs(int u,int fa){
	siz[u]=1;
	g[u][0]=1;
	for(int i=h[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa) continue;
		dfs(v,u);
		d[u]=max(d[u],d[v]);
		for(int j=ad[u];j>=0;j--){
			for(int k=1;k<=d[v];k++) g[u][j+k]=(g[u][j+k]+g[u][j]*f[v][k])%mod;
			g[u][j]=0;
		}
		siz[u]+=siz[v];
		ad[u]+=d[v];
	}
	d[u]++;
	for(int i=h[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa) continue;
		for(int j=0;j<=ad[u];j++) tmp[u][j]=g[u][j];
		for(int j=ad[u]-d[v];j>=0;j--){
			vl[u][j]=tmp[u][j+d[v]]*ksm(f[v][d[v]],mod-2)%mod;
			for(int k=j+1;k<=j+d[v];k++) tmp[u][k]=(tmp[u][k]-vl[u][j]*f[v][k-j]%mod+mod)%mod;
		}
		for(int j=1;j<=d[v];j++)
			for(int k=0;k<=ad[u]-d[v];k++){
				int val=f[v][j]*vl[u][k]%mod*iv[j+k]%mod;
				ans=(ans+val*k%mod*siz[v])%mod;
				f[u][j+1]=(f[u][j+1]+val*j)%mod;
			}
	}
	if(d[u]==1) f[u][1]=1;
}
void clr(int u,int fa){
	for(int i=0;i<=ad[u];i++) g[u][i]=0;
	for(int i=0;i<=d[u];i++) f[u][i]=0;
	ad[u]=d[u]=0;
	for(int i=h[u];i;i=ne[i]){
		int v=to[i];
		if(v==fa) continue;
		clr(v,u);
	}
}
void solve(){
	cin>>n;
	tot=0;
	for(int i=1;i<=n;i++) h[i]=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	ans=0;
	dfs(1,0);
	cout<<ans<<'\n';
	clr(1,0);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	//double st=clock();
	for(int i=0;i<2*N;i++) iv[i]=ksm(i,mod-2);
	cin>>c>>T;
	while(T--) solve();
	//double ed=clock();
	//cout<<fixed<<setprecision(3)<<(ed-st)/CLOCKS_PER_SEC<<'\n';
	return 0;
}