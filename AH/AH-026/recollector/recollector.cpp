#include <bits/stdc++.h>
using namespace std;

long long ks[5005];
int f[5005];
long long mod=998244353;
vector<int>a[5005];
int dp[5005][5005];
int to[5005],too[5005];
int rdp[5005][5005];
long long up[5005];
int cnt1,cnt2;
long long ksm(long long x,long long y){
	long long s=1;
	while(y){
		if (y%2) s=s*x%mod;
		x=x*x%mod;
		y=y/2;
	}
	return s;
}
long long ans[5005];
int dp1[5005];
void dfs(int w,int fa){
	f[w]=fa;
	too[w]=1;
	rdp[w][0]=1;
	for(int i=0;i<a[w].size();i++){
		if (a[w][i]==fa) continue;
		dfs(a[w][i],w);
//		to[a[w][i]]=1;
	}
	for(int i=0;i<a[w].size();i++){
		if (a[w][i]==fa) continue;
		for(int j=0;j<a[w].size();j++){
			if(a[w][j]==fa) continue;
			if(i==j) continue;
			memset(dp1,0,sizeof(dp1));
			for(int z=1;z<=too[a[w][j]];z++){
				for(int p=0;p<=to[a[w][i]];p++){
//					cnt2++;
					dp1[z+p]=(dp1[z+p]*1ll+dp[a[w][j]][z]*1ll*rdp[a[w][i]][p]%mod)%mod;
				}
			}
			to[a[w][i]]+=too[a[w][j]];
			for(int p=0;p<=to[a[w][i]];p++) rdp[a[w][i]][p]=dp1[p];
		//	cout<<a[w][i]<<" "<<a[w][j]<<" "<<to[a[w][i]]<<endl;
		//	for(int p=0;p<=to[a[w][i]];p++) cout<<rdp[a[w][i]][p]<<" ";
		//	cout<<endl;
		}
	}
	for(int i=0;i<a[w].size();i++){
		if (a[w][i]==fa) continue;
		for(int j=1;j<=too[a[w][i]];j++){
			for(int z=0;z<=to[a[w][i]];z++){
//				cnt1++;
				dp[w][j+1]=(dp[w][j+1]*1ll+dp[a[w][i]][j]*1ll*rdp[a[w][i]][z]%mod*ks[z+j]%mod*j%mod)%mod;
				up[a[w][i]]=(up[a[w][i]]+dp[a[w][i]][j]*1ll*rdp[a[w][i]][z]%mod*ks[z+j]%mod*j%mod)%mod;
			}
		}
		too[w]=max(too[w],too[a[w][i]]+1);
	}
	if (a[w].size()==1&&w!=1) dp[w][1]=1;
}
void back(int w){
	while(w!=1) ans[w]=(ans[w]*1ll+up[w])%mod,w=f[w];
}
void work(){
	int n;
	cin>>n;
	for(int i=1;i<=n;i++){
		for(int j=0;j<=n;j++){
			rdp[i][j]=0;
		}
	}
	for(int i=1;i<=n;i++) ans[i]=0;
	for(int i=1;i<=n;i++){
		for(int j=0;j<=n;j++){
			dp[i][j]=0;
		}
	}
	for(int i=1;i<=n;i++){
		to[i]=0;
	}
	for(int i=1;i<=n;i++){
		too[i]=0;
		up[i]=0;f[i]=0;
	}
	for(int i=1;i<=n;i++) a[i].clear();
//	for(int i=1;i<=n;i++) dp[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		a[u].push_back(v);
		a[v].push_back(u);
	}
	dfs(1,0);
//	for(int i=1;i<=n;i++) cout<<up[i]<<endl;
	for(int i=1;i<=n;i++) up[i]=(1+mod-up[i])%mod;
	for(int i=1;i<=n;i++) back(i);
	long long rt=0;
//	for(int i=1;i<=n;i++) cout<<too[i]<<endl;
	/*for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			cout<<dp[i][j]<<" ";
		}
		cout<<endl;
	}*/
	for(int i=1;i<=n;i++) rt=(rt+ans[i])%mod;
	cout<<rt<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
//	cout<<"1/2:"<<ksm(2,mod-2)<<endl;
//	cout<<"1/3:"<<ksm(3,mod-2)<<endl;
//	cout<<"2/3:"<<2ll*ksm(3,mod-2)<<endl;
//	cout<<"5/6:"<<5ll*ksm(6,mod-2)<<endl;
	for(int i=1;i<=5000;i++) ks[i]=ksm(i,mod-2);
	int c,t;
	cin>>c>>t;
	while(t--) work();
//	cout<<cnt1<<" "<<cnt2<<endl;
	return 0;
}
