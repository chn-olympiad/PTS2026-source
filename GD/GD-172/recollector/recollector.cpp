#include<bits/stdc++.h>
#define pb push_back
#define ll long long
#define N 5002
using namespace std;
void read(int &x){
	char c=getchar();
	while(c<'0'||c>'9') c=getchar();
	x=0;
	while('0'<=c&&c<='9') x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return ;
}
const int mod=998244353;
int inv[N];
void init_inv(){
	inv[1]=1;
	for(int i=2;i<N;++i) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
}
int C,T,n;
vector<int>e[N],son[N];
int p[N],f[N][N],siz[N],dep[N],sum_dep[N],sizl[N],sizr[N],gl[N][N],gr[N][N],t[N];
struct node{
	int len,p;
}a[N];
int cnta;
void dfs(int u,int fa){
	siz[u]=dep[u]=sum_dep[u]=1;
	son[u].pb(0);
	for(int v:e[u]){
		if(v==fa) continue;
		son[u].pb(v);
		dfs(v,u);
		siz[u]+=siz[v];
		sum_dep[u]+=dep[v];
		dep[u]=max(dep[u],dep[v]+1);
	}
	int num=son[u].size()-1,v;
	if(!num){f[u][1]=1; return ;}
	for(int i=0;i<=num+1;++i) sizl[i]=sizr[i]=0;
	for(int i=0;i<=num+1;++i) for(int j=0;j<=sum_dep[u]+1;++j) gl[i][j]=gr[i][j]=0;
	gl[0][0]=gr[num+1][0]=1;
	for(int i=1;i<=num;++i){
		v=son[u][i];
		sizl[i]=sizl[i-1]+dep[v];
		for(int j=1;j<=dep[v];++j){
			if(!f[v][j]) continue;
			for(int k=j;k<=sizl[i];++k)
				gl[i][k]=(gl[i][k]+1ll*gl[i-1][k-j]*f[v][j]%mod)%mod;			
		}
	}
	for(int i=num;i>=1;i--){
		v=son[u][i];
		sizr[i]=sizr[i+1]+dep[v];
		for(int j=1;j<=dep[v];++j){
			if(!f[v][j]) continue;
			for(int k=j;k<=sizr[i];++k)
				gr[i][k]=(gr[i][k]+1ll*gr[i+1][k-j]*f[v][j]%mod)%mod;			
		}
	}
	for(int i=1;i<=num;++i){
		v=son[u][i];
		for(int j=0;j<=sum_dep[u];++j) t[j]=0;
		for(int j=i-1;j<=sizl[i-1];++j){
			if(!gl[i-1][j]) continue;
			for(int k=num-i;k<=sizr[i+1];++k)
				t[j+k]=(t[j+k]+1ll*gl[i-1][j]*gr[i+1][k]%mod)%mod;
		}
//		for(int j=1;j<=dep[v];++j){
//			if(!f[v][j]) continue;
//			for(int k=j;k<=sum_dep[u];++k){
//				int P=1ll*f[v][j]*t[k-j]%mod*inv[k]%mod;
//				f[u][j+1]=(f[u][j+1]+1ll*P*j%mod)%mod;
//				p[v]=(p[v]+1ll*P*(k-j)%mod)%mod;
//			}
//		}
		cnta=0;
		for(int j=1;j<=dep[v];++j) if(f[v][j]) a[++cnta]=node{j,f[v][j]};
		for(int k=sum_dep[u]-dep[v];k>=num-1;--k){
			if(!t[k]) continue;
			for(int j=1;j<=cnta;++j){
				int P=1ll*a[j].p*t[k]%mod*inv[k+a[j].len]%mod;
				f[u][a[j].len+1]=(f[u][a[j].len+1]+1ll*P*a[j].len%mod)%mod;
				p[v]=(p[v]+1ll*P*k%mod)%mod;
			}
		}		
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init_inv();
	read(C),read(T);
	int u,v,ans; 
	while(T--){
		read(n);
		for(int i=0;i<=n;++i){
			e[i].clear(),son[i].clear();
			siz[i]=p[i]=dep[i]=0;
			for(int j=0;j<=n;++j) f[i][j]=0;
		}
		for(int i=1;i<n;++i){
			read(u),read(v);
			e[u].pb(v),e[v].pb(u);
		}
		dfs(1,0);
		ans=0;
		for(int i=1;i<=n;++i) ans=(ans+1ll*p[i]*siz[i]%mod)%mod;
		printf("%d\n",ans);
	}
	return 0;
} 
