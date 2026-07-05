#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int quick(int x,int y){int ans=1;while(y){(y&1)&&(ans=1ll*ans*x%mod);x=1ll*x*x%mod;y>>=1;}return ans;}
int n,ans;
vector<int> son[5005];
void add(int x,int y){son[x].push_back(y);}
int fa[5005],dep[5005],cnt[5005];
int inv[5005],dp[5005][5005];
int G[5005],H[5005];
void pre_solve(int y,int &sum){
	for(int i=0;i<=sum;i++){H[i]=G[i];G[i]=0;}
	for(int i=0;i<=sum;i++)
		for(int j=0;j<=dep[y];j++)
			G[i+j]=(G[i+j]+1ll*H[i]*dp[y][j])%mod;
	sum+=dep[y];
}
void solve(int x,int y,int sum,int usd){
	int now=-1;
	for(int i=0;i<=dep[y];i++)
		if(dp[y][i]){now=i;break;}
	int val=quick(dp[y][now],mod-2);
	for(int i=0;i<=sum;i++)	H[i]=G[i+now];
	for(int i=0;i<=sum;i++){
		for(int j=(now+1);j<=min(i+now,dep[y]);j++)
			H[i]=(H[i]-1ll*dp[y][j]*H[i-j+now])%mod;
		H[i]=1ll*H[i]*val%mod;
	}
	for(int i=0;i<=dep[y];i++)
		for(int j=0;j<=sum;j++)
			{int now=1ll*dp[y][i]*H[j]%mod*i%mod;dp[x][i+1]=(dp[x][i+1]+1ll*now*inv[i+j])%mod;ans=(ans+1ll*now*inv[i+j]%mod*usd)%mod;}
}
void dfs(int x,int pre){
	fa[x]=pre;dep[x]=1;cnt[x]=1;
	for(int i=0;i<son[x].size();i++)
		if(son[x][i]!=pre){int y=son[x][i];dfs(y,x);dep[x]=max(dep[x],dep[y]+1);cnt[x]+=cnt[y];}
	if(cnt[x]==1){dp[x][0]=0;dp[x][1]=1;return;}
	for(int i=0;i<=dep[x];i++)	dp[x][i]=0;
	int sum=0;G[0]=1;
	for(int i=0;i<son[x].size();i++)
		if(son[x][i]!=pre){int y=son[x][i];pre_solve(y,sum);}
	for(int i=0;i<son[x].size();i++)
		if(son[x][i]!=pre){int y=son[x][i];solve(x,y,sum-dep[y],cnt[x]-cnt[y]-1);}
	for(int i=0;i<=sum;i++){G[i]=0;H[i]=0;}
}
void work(){
	cin>>n;ans=0;
	for(int i=1;i<=n;i++)	son[i].resize(0);
	for(int i=1;i<=n;i++)	inv[i]=quick(i,mod-2);
	for(int i=2;i<=n;i++){int x,y;cin>>x>>y;add(x,y);add(y,x);}
	dfs(1,0);cout<<(ans+mod)%mod<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T,Id;cin>>Id>>T;
	while(T--)	work();
	return 0;
}
