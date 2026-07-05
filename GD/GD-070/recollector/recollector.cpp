#include <bits/stdc++.h>
using namespace std;
const long long p=998244353;
int cc,tt,n,f[5010][5010],dep[5010],sz[5010],dp[5010];
long long a[5010],tmp[5010],ans,tp[5010],t[5010],pw[5010];
vector<int> G[5010];
long long qpow(long long a,long long b){
	long long res=1;
	while(b){
		if(b&1) res=res*a%p;
		a=a*a%p;
		b>>=1;
	}
	return res;
}
void dfs(int u,int fa){
	sz[u]=dep[u]=f[u][0]=1;dp[u]=p;a[u]=0;
	int d=0,tg=0;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa) continue ;
		dfs(v,u);
		dep[u]=max(dep[u],dep[v]+1);
		dp[u]=min(dp[u],dp[v]+1);
		sz[u]+=sz[v];
		for(int j=d;j>=tg;j--){
			for(int k=dp[v];k<=dep[v];k++){
				tmp[j+k]=(tmp[j+k]+1ll*f[u][j]*f[v][k]%p)%p;
			}
		}
		d+=dep[v];
		tg+=dp[v];
		for(int j=0;j<=d;j++) f[u][j]=tmp[j],tmp[j]=0;//cout<<"tp"<<u<<' '<<j<<' '<<f[u][j]<<endl;
	}
	//for(int i=1;i<=d;i++) cout<<f[u][i]<<' ';
	//cout<<endl;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa) continue ;
		for(int j=tg;j<=d;j++) tmp[j]=f[u][j];
		for(int j=tg-dp[v];j<=d-dep[v];j++){
			tp[j]=1ll*tmp[j+dp[v]]*qpow(f[v][dp[v]],p-2)%p;
			for(int k=dp[v]+1;k<=dep[v];k++){
				tmp[j+k]=(tmp[j+k]+p-1ll*tp[j]*f[v][k]%p)%p;
			}
		}
		for(int j=dp[v];j<=dep[v];j++){
			for(int k=tg-dp[v];k<=d-dep[v];k++){
				//cout<<"ak"<<u<<' '<<k<<' '<<tp[k]<<endl;
				t[j]=(t[j]+tp[k]*f[v][j]%p*j%p*pw[j+k]%p)%p;
				a[v]=(a[v]+tp[k]*f[v][j]%p*j%p*pw[j+k]%p)%p;
			}
		}
		for(int j=tg;j<=d;j++) tmp[j]=0;
	}
	if(dp[u]==p){
		dp[u]=1;
		f[u][1]=1;
		return ;
	}
	for(int i=0;i<=d+1;i++) f[u][i+1]=t[i];
	for(int i=dp[u]-1;i<=dep[u]-1;i++) t[i]=0;//cout<<"f"<<u<<' '<<i<<' '<<f[u][i+1]<<endl;
	//cout<<"ak"<<u;
}
void que(int u,int fa){
	if(u!=1) ans=(ans+(1+p-a[u])*sz[u]%p)%p;
	//cout<<u<<' '<<a[u]<<' '<<(1+p-a[u])*sz[u]%p<<' '<<ans<<endl;
	for(int i=0;i<G[u].size();i++){
		int v=G[u][i];
		if(v==fa) continue ;
		que(v,u);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>cc>>tt;
	for(int i=1;i<=5000;i++) pw[i]=qpow(i,p-2);
	while(tt--){ans=0;
		scanf("%d",&n);
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) f[i][j]=0;
		for(int i=1;i<=n;i++) G[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		que(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}

