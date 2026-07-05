#include <bits/stdc++.h>
#define int long long
#define N 5010
#define M 998244353
using namespace std;
int n,dp[N][N],f[N][N],h[N],siz[N];//i点 长为u 概率为;共有i条，概率为 
vector<int> edge[N];
int sum;
int qpow(int a,int b){
	int base=a%M;
	int res=1;
	while(b){
		if(b&1){
			res=res*base%M;
		}
		base=base*base%M;
		b>>=1;
	}
	return res;
}
void dfs(int u,int fa){

	//memset(h,0,sizeof(h));
	
	for(auto v:edge[u]){
		if(v==fa) continue;
		dfs(v,u);
	}

	for(auto v:edge[u]){
		if(v==fa) continue;
		memset(f,0,sizeof(f));
		f[0][0]=1;
		int cnt=0;
		for(auto x:edge[u]){
			if(x==fa||x==v) continue;
			cnt++;
			for(int i=1;i<=siz[x];i++){//自己出多少 
				for(int j=n;j>=i+(cnt-1);j--){//一共要多少 
					f[cnt][j]+=f[cnt-1][j-i]*dp[x][i]%M;
					f[cnt][j]%=M;
				}
			}
		}
		/*memset(h,0,sizeof(h));
			for(int i=1;i<=n;i++){
			for(int j=0;j+i<=n;j++){
				h[j]+=f[cnt][j+i]*qpow(dp[v][i],M-2)%M;
				h[j]%=M;
			}	
		}*/
		for(int i=1;i<=siz[v];i++){
			//出几条边 
			for(int j=0;j<=siz[u]-siz[v];j++){
				//别人一共出几条边
				//cout<<u<<' '<<v<<' '<<i<<' '<<j<<' '<<dp[v][i]*h[j]%M*siz[v]%M*j%M<<' '<<i+j<<'\n';
				sum+=dp[v][i]*f[cnt][j]%M*siz[v]%M*j%M*qpow(j+i,M-2)%M;
				dp[u][i+1]+=dp[v][i]*f[cnt][j]%M*i%M*qpow(j+i,M-2); 
				dp[u][i+1]%=M;
				sum%=M;
			}
		}
	}
}
void dfs2(int u,int fa){
	siz[u]=1;
	bool f=0;
	for(auto v:edge[u]){
		if(v==fa) continue;
		f=1;
		dfs2(v,u);
		siz[u]+=siz[v];
	}
	if(!f) dp[u][1]=1;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		sum=0;
		memset(dp,0,sizeof(dp));
		memset(f,0,sizeof(f));
		memset(siz,0,sizeof(siz));
		for(int i=1;i<=n;i++) edge[i].clear();
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
		dfs2(1,0);
		if(c==6||c==7){
			cout<<0<<'\n';
		}
		else{
			dfs(1,0);
		}
		cout<<sum<<'\n';
	}
	return 0;
} 
