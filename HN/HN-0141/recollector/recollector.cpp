#include<bits/stdc++.h>
using namespace std;
const int N=5010,mod=998244353;
vector<int>q[N];
long long f[N],dp[N][N],dep[N],ans,p[N],siz[N];
long long ksm(long long x,int y){
	long long ans=1;
	while(y){
		if(y%2) ans=ans*x%mod;
		y=y/2;
		x=x*x%mod;
	}
	return ans;
}
void get(int u,int id,int F){
	//cout<<"u id F "<<u<<" "<<id<<" "<<F<<endl;
	int sum=0;
	for(int i=0;i<=siz[u];i++){
		f[u]=0;
	}
	f[0]=1;
	for(int i=0;i<q[u].size();i++){
		int v=q[u][i];
		if(v==F||v==id) continue;
		sum+=dep[v];
		for(int j=sum;j>=0;j--){
			f[j]=0;
			for(int k=1;k<=j&&k<=dep[v];k++){
				//cout<<j-k<<" "<<f[j-k]<<endl;
				(f[j]+=f[j-k]*dp[v][k])%=mod;
			}
		}
	}
	// for(int i=0;i<=sum;i++) cout<<f[i]<<" ";
	// 	cout<<endl;
	p[id]=0;
	for(int j=1;j<=dep[id];j++){
		long long t=0;
		for(int i=0;i<=sum;i++){
			t=(t+f[i]*dp[id][j]%mod*j%mod*ksm(i+j,mod-2)%mod)%mod;
		}
		dp[u][j+1]=(dp[u][j+1]+t)%mod;
		p[id]=(p[id]+t)%mod;
	}
//	cout<<"PP is "<<id<<" "<<p[id]<<endl;
	p[id]=(mod+1-p[id])%mod;
	ans=(ans+p[id]*siz[id])%mod;
}
void dfs(int u,int F){
	siz[u]=1;
	dep[u]=1;
	if(q[u].size()==1&&u!=1){
		dp[u][1]=1;
		// cout<<"u = "<<u<<endl;
		// for(int i=1;i<=dep[u];i++){
		// 	cout<<dp[u][i]<<" ";
		// }
		// cout<<endl;
		return;
	}
	for(int i=0;i<q[u].size();i++){
		int v=q[u][i];
		if(v==F) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		dep[u]=max(dep[u],dep[v]+1);
	}
	for(int i=0;i<q[u].size();i++){
		int v=q[u][i];
		if(v==F) continue;
		get(u,v,F);
	}
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		memset(dp,0,sizeof(dp));
		int n;
		cin>>n;
		//cout<<n<<endl;
		for(int i=1;i<=n;i++) q[i].clear();
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			q[x].push_back(y);
			q[y].push_back(x);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<endl;
	}
	return 0;
}