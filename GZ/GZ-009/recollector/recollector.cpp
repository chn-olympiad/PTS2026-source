//GZ-009  贵阳市第一中学 甘梓辰 
#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,p[5005][5005],mx[5005],sz[5005],ans;
vector<int> e[5005];
const int mod=998244353;
int dp[5005][2],inv[5005];
bool chk[5005][5005];
void dfs(int u,int fa){
	int flag=1,sum=0;
	mx[u]=1;
	sz[u]=1;
	for(int l=0;l<e[u].size();l++){
		int v=e[u][l];
		if(v==fa){
			continue;
		}
		dfs(v,u);
		sz[u]+=sz[v];
		mx[u]=max(mx[u],mx[v]+1);
		flag=0;
	}
	if(flag){
		p[u][1]=1;
	}else{
		dp[0][0]=1;
		for(int l=0;l<e[u].size();l++){
			int v=e[u][l];
			if(v==fa){
				continue;
			}
			sum+=mx[v];
			for(int i=sum;i>=0;i--){
				dp[i][0]=0;
				dp[i][1]=0;
				for(int j=1;j<=mx[v]&&i-j>=0;j++){
					if(p[v][j]){
						chk[u][j+1]=1;
					}
					if(i==j){
						dp[i][0]+=dp[i-j][0]*inv[i]%mod*p[v][j]%mod;
						dp[i][1]+=dp[i-j][0]*inv[i]%mod*sz[v]*j%mod*p[v][j]%mod;
					}else{
						dp[i][0]+=dp[i-j][0]*(i-j)%mod*inv[i]%mod*p[v][j]%mod;
						dp[i][1]+=dp[i-j][1]*(i-j)%mod*inv[i]%mod*p[v][j]%mod;
						dp[i][1]+=dp[i-j][0]*(i-j)%mod*inv[i]%mod*p[v][j]%mod*sz[v]*j%mod;
					}
				}
				dp[i][0]%=mod;
				dp[i][1]%=mod;
//				cout<<u<<"//"<<i<<"::"<<dp[i][0]<<" "<<dp[i][1]<<endl; 
			}
		}
		for(int i=0;i<=sum;i++){
			ans+=dp[i][1];
			dp[i][0]=dp[i][1]=0;
		}
//		cout<<u<<"ans:"<<ans<<endl;
		for(int x=2;x<=mx[u];x++){
			if(!chk[u][x]){
				continue;
			}
			sum=0;
			dp[0][0]=1;
			for(int l=0;l<e[u].size();l++){
				int v=e[u][l];
				if(v==fa){
					continue;
				}
				sum+=mx[v];
				for(int i=sum;i>=0;i--){
					dp[i][0]=0;
					dp[i][1]=0;
					for(int j=1;j<=mx[v]&&i-j>=0;j++){
						if(i-j>sum-mx[v]){
							continue;
						}
						if(i==j){
							if(j==x-1){
								dp[i][1]+=dp[i-j][0]*inv[i]%mod*p[v][j]%mod;
							}
							dp[i][0]+=dp[i-j][0]*inv[i]%mod*p[v][j]%mod;
						}else{
							dp[i][1]+=dp[i-j][1]*(i-j)%mod*inv[i]%mod*p[v][j]%mod;
							dp[i][0]+=dp[i-j][0]*(i-j)%mod*inv[i]%mod*p[v][j]%mod;
							if(j==x-1){
								dp[i][1]+=dp[i-j][0]*(i-j)%mod*inv[i]%mod*p[v][j]%mod;
							}
						}
					}
					dp[i][0]%=mod;
					dp[i][1]%=mod;
//					cout<<i<<":"<<dp[i][0]<<" "<<dp[i][1]<<endl;
				}
			}
			int y=0;
			for(int i=0;i<=sum;i++){
				y+=dp[i][1];
				dp[i][0]=dp[i][1]=0;
			}
			p[u][x]=y%mod*(x-1)%mod;                          
		}
	}
	if(u!=1){
		ans=(ans-sz[u]+mod)%mod;
	}
//	cout<<u<<":";
//	for(int i=1;i<=mx[u];i++){
//		cout<<p[u][i]<<" ";
//	}cout<<endl;
}
void solve(){
	ans=0;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v); 
		e[v].push_back(u); 
	}
	dfs(1,0);
	for(int i=1;i<=n;i++){
		e[i].clear();
		for(int j=0;j<=n;j++){
			p[i][j]=0;
			chk[i][j]=0;
		}
		mx[i]=0;
	}
	cout<<(mod-ans%mod)%mod<<endl;
}
int qp(int a,int x){
	int sum=1;
	while(x){
		if(x&1){
			sum=sum*a%mod;
		}
		x=x>>1;
		a=a*a%mod;
	}
	return sum;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	for(int i=1;i<=5000;i++){
		inv[i]=qp(i,mod-2);
	}
	while(t--){
		solve(); 
	}
	return 0;
}

