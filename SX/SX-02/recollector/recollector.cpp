#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 998244353
#define N 5005
int C,T,n,sz[N],mx[N],mn[N],f[N],dp[2][N][N],lo[2][N],hi[2][N],cnt[2],g[N][N],ans,inv[N];
vector<int>e[N];
void dfs(int x,int fa){
	sz[x]=1,mn[x]=0x3f3f3f3f;
	for(int i=e[x].size()-1,y;~i;--i){
		y=e[x][i];
		if(y==fa)continue;
		dfs(y,x),sz[x]+=sz[y],mx[x]=max(mx[x],mx[y]+1),mn[x]=min(mn[x],mn[y]+1);
	}
	if(sz[x]==1){
		g[x][1]=1,mx[x]=mn[x]=1;
		return;
	}
	for(int j=mn[x];j<=mx[x];++j)g[x][j]=0;
	dp[0][0][0]=dp[1][0][0]=1,lo[0][0]=lo[1][0]=hi[0][0]=hi[1][0]=0,cnt[0]=cnt[1]=0;
	for(int i=e[x].size()-1,y,h1=e[x].size()-1-(fa!=0);(~i)&&cnt[0]<h1;--i){
		y=e[x][i];
		if(y==fa)continue;
		++cnt[0],lo[0][cnt[0]]=lo[0][cnt[0]-1]+mn[y],hi[0][cnt[0]]=hi[0][cnt[0]-1]+mx[y];
		for(int j=lo[0][cnt[0]];j<=hi[0][cnt[0]];++j){
			dp[0][cnt[0]][j]=0;
			for(int k=max(mn[y],j-hi[0][cnt[0]-1]);k<=min(mx[y],j-lo[0][cnt[0]-1]);++k){
				dp[0][cnt[0]][j]=((ll)dp[0][cnt[0]-1][j-k]*g[y][k]+dp[0][cnt[0]][j])%mod;
			}
		}
	}
	for(int i=0,y,h1=e[x].size(),h2=e[x].size()-1-(fa!=0);i<h1&&cnt[1]<h2;++i){
		y=e[x][i];
		if(y==fa)continue;
		++cnt[1],lo[1][cnt[1]]=lo[1][cnt[1]-1]+mn[y],hi[1][cnt[1]]=hi[1][cnt[1]-1]+mx[y];
		for(int j=lo[1][cnt[1]];j<=hi[1][cnt[1]];++j){
			dp[1][cnt[1]][j]=0;
			for(int k=max(mn[y],j-hi[1][cnt[1]-1]);k<=min(mx[y],j-lo[1][cnt[1]-1]);++k){
				dp[1][cnt[1]][j]=((ll)dp[1][cnt[1]-1][j-k]*g[y][k]+dp[1][cnt[1]][j])%mod;
			}
		}
	}
	cnt[1]=0;
	for(int i=0,y,h1=e[x].size();i<h1;++i){
		y=e[x][i];
		if(y==fa)continue;
		for(int j=lo[0][cnt[0]]+lo[1][cnt[1]];j<=hi[0][cnt[0]]+hi[1][cnt[1]];++j){
			f[j]=0;
		}
		for(int j=lo[0][cnt[0]];j<=hi[0][cnt[0]];++j){
			for(int k=lo[1][cnt[1]];k<=hi[1][cnt[1]];++k){
				f[j+k]=(f[j+k]+(ll)dp[0][cnt[0]][j]*dp[1][cnt[1]][k])%mod;
			}
		}
		int sum=0;
		for(int j=lo[0][cnt[0]]+lo[1][cnt[1]];j<=hi[0][cnt[0]]+hi[1][cnt[1]];++j){
			for(int k=mn[y];k<=mx[y];++k){
				int s=(ll)g[y][k]*f[j]%mod*k%mod*inv[k+j]%mod;
				g[x][k+1]=(g[x][k+1]+s)%mod;
				sum=(sum+s)%mod;
			}
		}
		ans=(ans+(ll)sum*(sz[x]-sz[y]-1))%mod;
		--cnt[0],++cnt[1];
	}
}
void run(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i)e[i].clear();
	for(int i=1,u,v;i<=n-1;++i)scanf("%d%d",&u,&v),e[u].push_back(v),e[v].push_back(u);
	ans=0,dfs(1,0);
	printf("%d\n",ans);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&C,&T);
	inv[0]=inv[1]=1;
	for(int i=2;i<=5000;++i)inv[i]=(ll)(mod-mod/i)*inv[mod%i]%mod;
	while(T--)run();
	return 0;
}