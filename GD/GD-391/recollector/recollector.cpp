#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5010,mod=998244353;
int n,c,t,f[N][N],siz[N],ans,l[N][N],r[N][N],sum[N],ny[N];
vector<int> e[N];
int ksm(int xx,int yy){
	int an=1,p=xx;
	while(yy){
		if(yy&1)an*=p;
		an%=mod;
		p*=p;
		p%=mod;
		yy>>=1; 
	}
	return an;
}
void dfs(int x,int fa){
	siz[x]=1;
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y==fa)continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
	if(siz[x]==1){
		f[x][1]=1;
		return ;
	}
	l[0][0]=1;
	for(int i=1;i<=e[x].size();i++){
		int y=e[x][i-1];
		for(int j=0;j<=siz[x];j++){
			r[i][j]=0;
			if(y==fa)l[i][j]=l[i-1][j];
			else l[i][j]=0;
		}
		if(y==fa)continue;
		for(int j=0;j<=siz[x]-siz[y];j++){
			for(int k=0;k<=siz[y];k++){
				l[i][j+k]+=l[i-1][j]*f[y][k]%mod;
			}
		}
	}
	r[(int)e[x].size()][0]=1;
	for(int i=(int)e[x].size()-1;i>=0;i--){
		int y=e[x][i];
		for(int j=0;j<=siz[x];j++){
			if(y==fa)r[i][j]=r[i+1][j];
			else r[i][j]=0;
		}
		if(y==fa)continue;
		for(int j=0;j<=siz[x]-siz[y];j++){
			for(int k=0;k<=siz[y];k++){
				r[i][j+k]+=r[i+1][j]*f[y][k]%mod;
				r[i][j+k]%=mod;
			}
		}
	}
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y==fa)continue;
		for(int i=0;i<=siz[x];i++){
			sum[i]=0;
		}
		for(int j=0;j<=siz[x];j++){
			for(int k=0;k<=siz[x];k++){
				sum[j+k]+=l[i][j]*r[i+1][k]%mod;
				sum[j+k]%=mod;
			}
		}
		for(int j=0;j<=siz[y];j++){
			for(int k=0;k<=siz[x];k++){
				ans+=siz[y]*f[y][j]%mod*sum[k]%mod*k%mod*ny[j+k]%mod;
				ans%=mod;
				f[x][j+1]+=f[y][j]*sum[k]%mod*j%mod*ny[j+k]%mod;
				f[x][j+1]%=mod;
			}
		}
	}
}
void solve(){
	ans=0;
	for(int i=1;i<=n;i++){
		e[i].clear();
		for(int j=1;j<=n;j++){
			f[i][j]=0;
		}
	}
	scanf("%lld",&n);
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%lld %lld",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	printf("%lld\n",ans);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld %lld",&c,&t);
	for(int i=0;i<N;i++){
		ny[i]=ksm(i,mod-2);
	}
	while(t--){
		solve();
	}
	return 0;
}//Win@2026SX_Day1#AK!
