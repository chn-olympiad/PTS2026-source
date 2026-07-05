#include<bits/stdc++.h>
#define pb push_back
#define int long long
#define M(a) memset(a,0,sizeof a)
using namespace std;
const int N=5005,mod=998244353;
int T,n,u,v,len,sz[N],f[N][N],g[N][N],pre[N][N],suf[N][N],ans;
vector<int> G[N],son[N];
int inv(int x,int y=mod-2){
	int cnt=1;
	while(y){
		if(y&1) cnt=cnt*x%mod;
		x=x*x%mod; y>>=1;
	}
	return cnt;
}
void add(int &x,int y){
	x+=y;
	if(x>=mod) x-=mod;
}
void kpsk(int u){
	pre[0][0]=1;
	for(int i=1;i<=len;i++){
		int v=son[u][i];
		for(int p=0;p<sz[u];p++)
			for(int q=1;q<=sz[v];q++)
				add(pre[i][p+q],pre[i-1][p]*f[v][q]%mod);
		sz[u]+=sz[v];
	}
	sz[u]=1;
	suf[len+1][0]=1;
	for(int i=len;i;i--){
		int v=son[u][i];
		for(int p=0;p<sz[u];p++)
			for(int q=1;q<=sz[v];q++)
				add(suf[i][p+q],suf[i+1][p]*f[v][q]%mod);
		sz[u]+=sz[v];
	}
	for(int i=1;i<=len;i++){
		for(int p=0;p<=n;p++) g[i][p]=0;
		if(i==1){
			for(int p=0;p<sz[u]-sz[v];p++) g[i][p]=suf[i+1][p];
		}
		else if(i==len){
			for(int p=0;p<sz[u]-sz[v];p++) g[i][p]=pre[i-1][p];
		}
		else{
			for(int p=0;p<sz[u]-sz[v];p++)
				for(int q=0;q<=p;q++)
					add(g[i][p],pre[i-1][q]*suf[i+1][p-q]%mod);	
		}
	}
	for(int i=1;i<=len+1;i++)
		for(int j=0;j<=n;j++)
			pre[i][j]=suf[i][j]=0;
}
void dfs(int u,int fa){
	sz[u]=1;
	if(G[u].size()==1&&G[u][0]==fa){
		f[u][1]=1;
		return;
	}
	son[u].pb(0);
	for(int v:G[u]){
		if(v==fa) continue;
		dfs(v,u);
		son[u].pb(v);
	}
	len=son[u].size()-1;//
	kpsk(u);
//	printf("vertex:%d ",u);
//	for(int i=1;i<=len;i++) for(int k=0;k<sz[u]-sz[son[u][i]];k++) 
//		printf("sonid=%d,l[u]=%d,g=%d ",i,k,g[i][k]);
//	printf("\n");
	for(int i=1;i<=len;i++){
		int v=son[u][i];
		for(int k=1;k<=sz[v];k++)
			for(int p=0;p<sz[u]-sz[v];p++)
				add(f[u][k+1],f[v][k]*g[i][p]%mod*k%mod*inv(k+p)%mod);
	}
	for(int i=1;i<=len;i++){
		int v=son[u][i],gl=0;
		for(int p=1;p<=sz[v];p++)
			for(int q=0;q<sz[u]-sz[v];q++)
				add(gl,f[v][p]*g[i][q]%mod*q%mod*inv(p+q)%mod);
		add(ans,gl*sz[v]%mod);
	}
}
void clr(){
	ans=0;
	for(int i=1;i<=n;i++){
		G[i].clear(); son[i].clear();
		sz[i]=0;
		for(int k=1;k<=n;k++) f[i][k]=0;
	}
}
void debug(){
	puts("---------------------------------");
	for(int i=1;i<=n;i++){
		printf("#%d: ",i);
		for(int k=1;k<=n;k++) printf("k=%d,f=%d ",k,f[i][k]);
		
		puts("");
	}
	puts("---------------------------------");
}
void solve(){
	scanf("%lld",&n); clr();
	for(int i=1;i<n;i++){
		scanf("%lld%lld",&u,&v);
		G[u].pb(v); G[v].pb(u);
	}
	dfs(1,0);
//	debug();
	printf("%lld\n",ans);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%*lld%lld",&T);
	while(T--) solve();
	return 0;
}
